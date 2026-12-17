#pragma once

#include <webgpu/webgpu_cpp.h>

#include <span>

struct SDL_Window;

namespace jekyll
{
    enum class JekyllWebGpuState : int8_t
    {
        QueueNotAvailable = -5,
        DeviceInitFailed = -4,
        AdapterNotAvailable = -3,
        InstanceInitFailed = -2,
        Uninitialized = -1,
        Initialized = 0
    };

    class JekyllWebGpuDriver
    {
    public:
        JekyllWebGpuDriver();
        ~JekyllWebGpuDriver();

        const wgpu::Instance& GetInstance() const { return m_instance; }
        const wgpu::Device& GetDevice() const { return m_device; }
        const wgpu::Queue& GetQueue() const { return m_queue; }

        JekyllWebGpuState GetDriverState() const { return m_state; }

        wgpu::Surface CreateHwndSurface(SDL_Window* sdlWindowHandle) const;

        wgpu::RenderPassEncoder BeginRenderPass(
            uint32_t colorAttachCount, wgpu::RenderPassColorAttachment* colorAttachments,
            wgpu::RenderPassDepthStencilAttachment* depthStencilAttachment = nullptr, wgpu::QuerySet querySet = nullptr,
            wgpu::PassTimestampWrites* timestampWrites = nullptr);
        void EndRenderPass(wgpu::RenderPassEncoder& passEncoder);

        void Tick() const;

    private:
        wgpu::Instance m_instance;
        wgpu::Device m_device;
        wgpu::Queue m_queue;

        wgpu::CommandEncoder m_curRenderPassEncoder;

        JekyllWebGpuState m_state;
    };
} // namespace jekyll
