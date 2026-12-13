#include <cosmic/Graphics.hpp>
#include "MetalBridge.hpp"

EXPORT CGraphicsSettings createFromHardware()
{
    return {};
}

EXPORT bool valid(const CGraphicsSettings* settings)
{
    if (settings == nullptr)
        return false;

    if (settings->width == 0 || settings->height == 0)
        return false;

    if (settings->min_width > settings->width ||
        settings->min_height > settings->height)
        return false;

    return true;
}

EXPORT CGraphicsContext init(const CGraphicsSettings* settings, const std::uint64_t sysFlags) {
    CGraphicsContext ctx{};

    ctx.name = "Mtl";

    ctx.settings = settings
        ? *settings
        : createFromHardware();

    if (!valid(&ctx.settings))
        return ctx;

    ctx.impl = static_cast<CGraphicsCtxImpl*>(
        cosmic_mtl_create(sysFlags)
    );

    // TODO: Generate the context UUIDv4.
    // A nullptr impl indicates creation failure.

    return ctx;
}

EXPORT void destroy(CGraphicsContext* ctx)
{
    if (!ctx || !ctx->impl)
        return;

    cosmic_mtl_destroy(
        static_cast<void*>(ctx->impl)
    );

    ctx->impl = nullptr;
}


EXPORT void startFrame(CGraphicsContext* ctx)
{
    if (!ctx || !ctx->impl)
        return;

    cosmic_mtl_start_frame(
        static_cast<void*>(ctx->impl)
    );
}

EXPORT void endFrame(CGraphicsContext* ctx)
{
    if (!ctx || !ctx->impl)
        return;

    cosmic_mtl_end_frame(
        static_cast<void*>(ctx->impl)
    );
}