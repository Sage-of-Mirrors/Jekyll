#pragma once

#include <webgpu/webgpu_cpp.h>

#include <span>

struct SDL_Window;

namespace jekyll
{
    class JekyllWebGpuDriver
    {
    public:
        JekyllWebGpuDriver();
        ~JekyllWebGpuDriver();

        const wgpu::Instance& GetInstance() const { return m_instance; }
        const wgpu::Device& GetDevice() const { return m_device; }
        const wgpu::Queue& GetQueue() const { return m_queue; }

        wgpu::TextureView CreateTextureView(wgpu::Texture& texture, wgpu::TextureFormat format,
                                            wgpu::TextureViewDimension dimension, uint32_t baseMipLevel = 0,
                                            uint32_t mipLevelCount = WGPU_MIP_LEVEL_COUNT_UNDEFINED,
                                            uint32_t baseArrayLayer = 0,
                                            uint32_t arrayLayerCount = WGPU_ARRAY_LAYER_COUNT_UNDEFINED,
                                            wgpu::TextureAspect aspect = wgpu::TextureAspect::All,
                                            wgpu::TextureUsage usage = wgpu::TextureUsage::None) const;
        void ReleaseTextureView(WGPUTextureView texView) const;

        wgpu::RenderPassColorAttachment CreateRenderPassColorAttachment(
            wgpu::TextureView& texView, uint32_t depthSlice = WGPU_DEPTH_SLICE_UNDEFINED,
            wgpu::TextureView* resolveTarget = nullptr, wgpu::LoadOp loadOp = wgpu::LoadOp::Clear,
            wgpu::StoreOp storeOp = wgpu::StoreOp::Store, wgpu::Color clearValue = {0.39, 0.58, 0.93, 1.0}) const;

        wgpu::RenderPassEncoder BeginRenderPass(
            wgpu::RenderPassColorAttachment* colorAttachments, uint32_t colorAttachCount,
            wgpu::RenderPassDepthStencilAttachment* depthStencilAttachment = nullptr, wgpu::QuerySet querySet = nullptr,
            wgpu::PassTimestampWrites* timestampWrites = nullptr);
        void EndRenderPass(wgpu::RenderPassEncoder& passEncoder);

        wgpu::Surface CreateHwndSurface(SDL_Window* sdlWindowHandle) const;

        void ConfigureSurface(wgpu::Surface& surface, uint32_t width, uint32_t height,
                              wgpu::TextureFormat format = wgpu::TextureFormat::RGBA8Unorm,
                              wgpu::TextureUsage usage = wgpu::TextureUsage::None,
                              wgpu::PresentMode presentMode = wgpu::PresentMode::Fifo,
                              wgpu::CompositeAlphaMode alphaMode = wgpu::CompositeAlphaMode::Auto,
                              uint32_t viewFormatsCount = 0, wgpu::TextureFormat* viewFormats = nullptr) const;
        void UnconfigureSurface(wgpu::Surface& surface) const;

        void Tick() const;

    private:
        wgpu::Instance m_instance{};
        wgpu::Device m_device{};
        wgpu::Queue m_queue{};

        wgpu::CommandEncoder m_curRenderPassEncoder{};
    };
} // namespace jekyll
