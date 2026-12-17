#include "app/JekyllWebGpuDriver.hpp"

#include <SDL3/SDL.h>
#include <array>
#include <cstdint>
#include <functional>
#include <iostream>

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

namespace
{
    constexpr int kWgpuRequiredFeatureCount{1};
    constexpr std::array<wgpu::InstanceFeatureName, kWgpuRequiredFeatureCount> kWgpuRequiredFeatures{
        wgpu::InstanceFeatureName::TimedWaitAny};

    wgpu::Adapter RequestAdapter(wgpu::Instance& wgpuInstance)
    {
        wgpu::Adapter acquired_adapter;

        wgpu::RequestAdapterOptions adapter_options;
        auto onRequestAdapter = [&](wgpu::RequestAdapterStatus status, wgpu::Adapter adapter,
                                    wgpu::StringView message) {
            if (status != wgpu::RequestAdapterStatus::Success)
            {
                std::printf("Failed to get an adapter: %s\n", message.data);
                return;
            }
            acquired_adapter = std::move(adapter);
        };

        wgpu::Future waitAdapterFunc{
            wgpuInstance.RequestAdapter(&adapter_options, wgpu::CallbackMode::WaitAnyOnly, onRequestAdapter)};
        wgpu::WaitStatus waitStatusAdapter = wgpuInstance.WaitAny(waitAdapterFunc, UINT64_MAX);

        return acquired_adapter;
    }

    wgpu::Device RequestDevice(wgpu::Instance& wgpuInstance, wgpu::Adapter& wgpuAdapter)
    {
        // Set device callback functions
        wgpu::DeviceDescriptor device_desc;
        device_desc.SetDeviceLostCallback(wgpu::CallbackMode::AllowSpontaneous,
                                          [](const wgpu::Device&, wgpu::DeviceLostReason type, wgpu::StringView msg) {
                                              std::fprintf(stderr, "%i error: %s\n", static_cast<int>(type), msg.data);
                                          });
        device_desc.SetUncapturedErrorCallback([](const wgpu::Device&, wgpu::ErrorType type, wgpu::StringView msg) {
            std::fprintf(stderr, "%i error: %s\n", static_cast<int>(type), msg.data);
        });

        wgpu::Device acquired_device;
        auto onRequestDevice = [&](wgpu::RequestDeviceStatus status, wgpu::Device local_device,
                                   wgpu::StringView message) {
            if (status != wgpu::RequestDeviceStatus::Success)
            {
                std::printf("Failed to get an device: %s\n", message.data);
                return;
            }
            acquired_device = std::move(local_device);
        };

        wgpu::Future waitDeviceFunc{
            wgpuAdapter.RequestDevice(&device_desc, wgpu::CallbackMode::WaitAnyOnly, onRequestDevice)};
        wgpu::WaitStatus waitStatusDevice = wgpuInstance.WaitAny(waitDeviceFunc, UINT64_MAX);

        return acquired_device;
    }
} // namespace

jekyll::JekyllWebGpuDriver::JekyllWebGpuDriver()
    : m_instance(), m_device(), m_queue(), m_curRenderPassEncoder(), m_state(JekyllWebGpuState::Uninitialized)
{
    wgpu::InstanceDescriptor instance_desc{.requiredFeatureCount = kWgpuRequiredFeatureCount,
                                           .requiredFeatures = kWgpuRequiredFeatures.data()};
    m_instance = wgpu::CreateInstance(&instance_desc);
    if (!m_instance)
    {
        m_state = JekyllWebGpuState::InstanceInitFailed;
        return;
    }

    wgpu::Adapter adapter = RequestAdapter(m_instance);
    if (!adapter)
    {
        m_state = JekyllWebGpuState::AdapterNotAvailable;
        return;
    }

    m_device = RequestDevice(m_instance, adapter);
    if (!m_device)
    {
        m_state = JekyllWebGpuState::DeviceInitFailed;
        return;
    }

    m_queue = m_device.GetQueue();
    if (!m_queue)
    {
        m_state = JekyllWebGpuState::QueueNotAvailable;
        return;
    }

    m_state = JekyllWebGpuState::Initialized;
}

jekyll::JekyllWebGpuDriver::~JekyllWebGpuDriver() {}

wgpu::Surface jekyll::JekyllWebGpuDriver::CreateHwndSurface(SDL_Window* sdlWindowHandle) const
{
    wgpu::SurfaceDescriptor surfaceDesc{};

    wgpu::SurfaceSourceWindowsHWND surfaceSrcHwnd{};
    surfaceSrcHwnd.hinstance = GetModuleHandle(nullptr);
    surfaceSrcHwnd.hwnd =
        SDL_GetPointerProperty(SDL_GetWindowProperties(sdlWindowHandle), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);

    surfaceDesc.nextInChain = &surfaceSrcHwnd;

    return m_instance.CreateSurface(&surfaceDesc);
}

wgpu::RenderPassEncoder jekyll::JekyllWebGpuDriver::BeginRenderPass(
    uint32_t colorAttachCount, wgpu::RenderPassColorAttachment* colorAttachments,
    wgpu::RenderPassDepthStencilAttachment* depthStencilAttachment, wgpu::QuerySet querySet,
    wgpu::PassTimestampWrites* timestampWrites)
{
    if (m_curRenderPassEncoder)
    {
        return nullptr;
    }
    if (!colorAttachments || !colorAttachCount)
    {
        return nullptr;
    }

    wgpu::CommandEncoderDescriptor encoderDesc{};
    m_curRenderPassEncoder = m_device.CreateCommandEncoder(&encoderDesc);

    wgpu::RenderPassDescriptor renderPassDesc{.colorAttachmentCount = colorAttachCount,
                                              .colorAttachments = colorAttachments,
                                              .depthStencilAttachment = depthStencilAttachment,
                                              .occlusionQuerySet = querySet,
                                              .timestampWrites = timestampWrites};
    return m_curRenderPassEncoder.BeginRenderPass(&renderPassDesc);
}

void jekyll::JekyllWebGpuDriver::EndRenderPass(wgpu::RenderPassEncoder& passEncoder)
{
    passEncoder.End();

    wgpu::CommandBuffer cmdBuffer = m_curRenderPassEncoder.Finish();
    m_queue.Submit(1, &cmdBuffer);

    passEncoder = nullptr;
    m_curRenderPassEncoder = nullptr;
}

void jekyll::JekyllWebGpuDriver::Tick() const
{
    if (m_device)
    {
        m_device.Tick();
    }
}
