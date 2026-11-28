
#ifndef VCAT_VIDEO_PIPELINE_H
#define VCAT_VIDEO_PIPELINE_H

#include "vcat_plugin_api.h"
#include "video2ascii_converter.h"
#include "video_manager.h"
#include <stdint.h>

/**
 * @brief Per-frame processing times, accumulated on the streaming thread and logged as a
 *        summary once per window (FRAME_TIMING_WINDOW_US).
 *
 * All times are microseconds from g_get_monotonic_time(). Only the appsink callback touches
 * this, always on the same streaming thread, so it needs no locking.
 */
typedef struct FrameTimingStats
{
    int64_t windowStartUs; ///< 0 until the first frame of a window arrives.
    int frames;
    int64_t mapSumUs; ///< Pull the sample and map the frame.
    int64_t mapMaxUs;
    int64_t copySumUs; ///< RGBA -> Pixel copy.
    int64_t copyMaxUs;
    int64_t convertSumUs; ///< Pixel buffer -> ASCII frame.
    int64_t convertMaxUs;
    int64_t totalSumUs; ///< Whole callback.
    int64_t totalMaxUs;
} FrameTimingStats;

typedef struct PipelineContext
{
    bool resolutionSet;
    Rectangle videoSize;
    matrix_t pixelBuffer;
    GstElement *appsink;
    GstElement *pipeline;
    Video2AsciiConverter *converter;
    OnCapsChangeCB capsChangeCB;
    FrameTimingStats timing;
} PipelineContext;

typedef struct VideoPipeline
{
    PipelineContext context;
} VideoPipeline;

VideoPipeline *vcatVideoPipelineCreate(VCatPluginHandle videoSource, Video2AsciiConverter *converter);

void vcatVideoPipelineFree(VideoPipeline *pipeline);

void vcatVideoPipelineStart(VideoPipeline *pipeline);

void vcatVideoPipelineStop(VideoPipeline *pipeline);

#endif // VCAT_VIDEO_PIPELINE_H
