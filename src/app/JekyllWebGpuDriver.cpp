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
{
    wgpu::InstanceDescriptor instance_desc = {};
    instance_desc.requiredFeatureCount = kWgpuRequiredFeatureCount;
    instance_desc.requiredFeatures = kWgpuRequiredFeatures.data();
    m_instance = wgpu::CreateInstance(&instance_desc);

    wgpu::Adapter adapter = RequestAdapter(m_instance);
    m_device = RequestDevice(m_instance, adapter);

    m_queue = m_device.GetQueue();
}

jekyll::JekyllWebGpuDriver::~JekyllWebGpuDriver() {}

wgpu::TextureView jekyll::JekyllWebGpuDriver::CreateTextureView(wgpu::Texture& texture, wgpu::TextureFormat format,
                                                                wgpu::TextureViewDimension dimension,
                                                                uint32_t baseMipLevel, uint32_t mipLevelCount,
                                                                uint32_t baseArrayLayer, uint32_t arrayLayerCount,
                                                                wgpu::TextureAspect aspect,
                                                                wgpu::TextureUsage usage) const
{
    wgpu::TextureViewDescriptor viewDesc{};
    viewDesc.format = format;
    viewDesc.dimension = dimension;
    viewDesc.baseMipLevel = baseMipLevel;
    viewDesc.mipLevelCount = mipLevelCount;
    viewDesc.baseArrayLayer = baseArrayLayer;
    viewDesc.arrayLayerCount = arrayLayerCount;
    viewDesc.aspect = aspect;
    viewDesc.usage = usage;

    return texture.CreateView(&viewDesc);
}

void jekyll::JekyllWebGpuDriver::ReleaseTextureView(WGPUTextureView texView) const
{
    if (texView)
    {
        wgpuTextureViewRelease(texView);
    }
}

wgpu::RenderPassColorAttachment jekyll::JekyllWebGpuDriver::CreateRenderPassColorAttachment(
    wgpu::TextureView& texView, uint32_t depthSlice, wgpu::TextureView* resolveTarget, wgpu::LoadOp loadOp,
    wgpu::StoreOp storeOp, wgpu::Color clearValue) const
{
    wgpu::RenderPassColorAttachment colorAttach{};
    colorAttach.view = texView;
    colorAttach.depthSlice = depthSlice;
    colorAttach.resolveTarget = resolveTarget ? *resolveTarget : nullptr;
    colorAttach.loadOp = loadOp;
    colorAttach.storeOp = storeOp;
    colorAttach.clearValue = clearValue;

    return colorAttach;
}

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

void jekyll::JekyllWebGpuDriver::ConfigureSurface(wgpu::Surface& surface, uint32_t width, uint32_t height,
                                                  wgpu::TextureFormat format, wgpu::TextureUsage usage,
                                                  wgpu::PresentMode presentMode, wgpu::CompositeAlphaMode alphaMode,
                                                  uint32_t viewFormatsCount, wgpu::TextureFormat* viewFormats) const
{
    wgpu::SurfaceConfiguration surfaceConfig{};
    surfaceConfig.device = m_device;
    surfaceConfig.width = width;
    surfaceConfig.height = height;
    surfaceConfig.format = format;
    surfaceConfig.usage = usage;
    surfaceConfig.presentMode = presentMode;
    surfaceConfig.alphaMode = alphaMode;
    surfaceConfig.viewFormatCount = viewFormatsCount;
    surfaceConfig.viewFormats = viewFormats;

    surface.Configure(&surfaceConfig);
}

void jekyll::JekyllWebGpuDriver::UnconfigureSurface(wgpu::Surface& surface) const
{
    if (surface)
    {
        surface.Unconfigure();
    }
}

void jekyll::JekyllWebGpuDriver::Tick() const { m_device.Tick(); }

wgpu::RenderPassEncoder jekyll::JekyllWebGpuDriver::BeginRenderPass(
    wgpu::RenderPassColorAttachment* colorAttachments, uint32_t colorAttachCount,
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

    wgpu::RenderPassDescriptor renderPassDesc{};
    renderPassDesc.colorAttachmentCount = colorAttachCount;
    renderPassDesc.colorAttachments = colorAttachments;
    renderPassDesc.depthStencilAttachment = depthStencilAttachment;
    renderPassDesc.occlusionQuerySet = querySet;
    renderPassDesc.timestampWrites = timestampWrites;

    return m_curRenderPassEncoder.BeginRenderPass(&renderPassDesc);
}

void jekyll::JekyllWebGpuDriver::EndRenderPass(wgpu::RenderPassEncoder& passEncoder)
{
    passEncoder.End();

    wgpu::CommandBufferDescriptor cmdBufferDesc{};
    wgpu::CommandBuffer cmdBuffer = m_curRenderPassEncoder.Finish();

    m_queue.Submit(1, &cmdBuffer);

    passEncoder = nullptr;
    m_curRenderPassEncoder = nullptr;
}
