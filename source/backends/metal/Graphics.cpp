#include <limits>
#include <cmath>
#include <uuid/uuid.h>

#include "cosmic/Graphics/Graphics.hpp"
#include "MetalBridge.hpp"

EXPORT CGraphicsSettings createFromHardware()
{
    const auto displayW = cosmic_mtl_display_width();
    const auto displayH = cosmic_mtl_display_height();
    const auto displayR = cosmic_mtl_display_refresh_rate();

    constexpr auto maxRefresh = std::numeric_limits<uint16_t>::max();

    return {
        .title = "Cosmic App",

        .width = static_cast<std::uint16_t>(
            displayW > 0
                ? std::min(displayW, 1280U)
                : 1280U
        ),

        .height = static_cast<std::uint16_t>(
            displayH > 0
                ? std::min(displayH, 720U)
                : 720U
        ),

        .refresh_rate = static_cast<std::uint16_t>(
            std::isfinite(displayR) &&
            displayR > 0 &&
            displayR <= maxRefresh ? std::round(displayR) : 0
        ),

        .min_width = 0,
        .min_height = 0,
        .msaa_samples = 1,
        .colour_bits = 32,
        .depth_bits = 32,
        .stencil_bits = 8,
    };
}

EXPORT bool valid(const CGraphicsSettings* settings)
{
    if (settings == nullptr)
        return false;

    if (settings->width == 0 || settings->height == 0)
        return false;

    if (settings->min_width > settings->width || settings->min_height > settings->height)
        return false;

    return true;
}

EXPORT CGraphicsContext init(const CGraphicsSettings* settings, const std::uint64_t sysFlags) {
    CGraphicsContext ctx{};

    ctx.name = "Mtl";

    ctx.settings = settings ? *settings : createFromHardware();

    if (!valid(&ctx.settings))
        return ctx;

    ctx.impl = static_cast<CGraphicsCtxImpl*>(
        cosmic_mtl_create(sysFlags)
    );

    ctx.uuid.resize(36);
    
    uuid_t _uuid;
    uuid_generate_random(_uuid);
    uuid_unparse_lower(_uuid, ctx.uuid.data());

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