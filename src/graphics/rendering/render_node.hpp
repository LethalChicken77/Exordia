#pragma once
#include "graphics/resources/texture_resource.hpp"
#include "graphics/resources/buffer.hpp"
#include "render_context.hpp"

namespace graphics
{

struct InputImage
{
    uint32_t set;
    uint32_t binding;
    Image* image;
};

struct InputBuffer
{
    uint32_t set;
    uint32_t binding;
    Buffer* image;
};

struct RenderResult
{
    std::vector<Image*> images;
    std::vector<Buffer*> buffers;
};

/// @brief An abstract render step
class IRenderNode
{
public:
    virtual void Execute(const FrameContext& context, Image* pResult, Image* pDepthResult) = 0;
    virtual void Execute(const FrameContext& context, RenderResult* pResult) = 0;

    void AddImage(Image* pImage, uint32_t set, uint32_t binding) noexcept;
    void AddBuffer(Buffer* pBuffer, uint32_t set, uint32_t binding) noexcept;
private:
    std::vector<InputImage> inputImages;
    std::vector<InputBuffer> inputBuffers;
};

/// @brief Takes buffers and images as input, returns an image as output
class RenderPass : public IRenderNode
{
public:
    void Execute(const FrameContext& context, Image* pResult, Image* pDepthResult) override;
    void Execute(const FrameContext& context, RenderResult* pResult) override;
private:
    void bindInputs();
};

/// @brief A set of render passes and their data
/// @note Only owns internal images and buffers. Inputs and outputs must be passed.
class RenderStage : public IRenderNode
{
public:
    RenderStage(uint32_t maxResources = 32);
    void Execute(const FrameContext& context, Image* pResult, Image* pDepthResult) override;
    void Execute(const FrameContext& context, RenderResult* pResult) override;
private:
    std::vector<Image> images{};
    std::vector<Buffer> buffers{};
};

} // namespace graphics