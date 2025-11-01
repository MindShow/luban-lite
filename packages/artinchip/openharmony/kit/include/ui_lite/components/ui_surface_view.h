/*
 * Copyright (c) 2020-2021 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef GRAPHIC_LITE_UI_SURFACE_VIEW_H
#define GRAPHIC_LITE_UI_SURFACE_VIEW_H

/**
 * @addtogroup UI_Components
 * @{
 *
 * @brief Defines UI components such as buttons, texts, images, lists, and progress bars.
 *
 * @since 1.0
 * @version 1.0
 */

/**
 * @file ui_surface_view.h
 *
 * @brief Declares the surface view that interacts with the multimedia to achieve camera preview and video playback.
 *
 * @since 1.0
 * @version 1.0
 */

#include "components/ui_view.h"
#include <functional>
#if 1 

namespace OHOS {
/**
 * @brief Represents a surface view that interacts with the multimedia to achieve camera preview and video playback.
 *
 * @since 1.0
 * @version 1.0
 */
class UISurfaceView : public UIView {
public:
    static std::function<void()> staticFunctionPtr;
    /**
     * @brief A constructor used to create a <b>UISurfaceView</b> instance.
     *
     * @since 1.0
     * @version 1.0
     */
    UISurfaceView();

    /**
     * @brief A destructor used to delete the <b>UISurfaceView</b> instance.
     *
     * @since 1.0
     * @version 1.0
     */
    ~UISurfaceView();

    /**
     * @brief Sets the position for this view.
     *
     * @param x Indicates the x-coordinate to set.
     * @param y Indicates the y-coordinate to set.
     * @since 1.0
     * @version 1.0
     */
    void SetPosition(int16_t x, int16_t y) override;

    /**
     * @brief Sets the position and size for this view.
     *
     * @param x Indicates the x-coordinate to set.
     * @param y Indicates the y-coordinate to set.
     * @param width Indicates the width to set.
     * @param height Indicates the height to set.
     * @since 1.0
     * @version 1.0
     */
    void SetPosition(int16_t x, int16_t y, int16_t width, int16_t height) override;

    /**
     * @brief Adjusts the size of this view.
     *
     * @param width Indicates the new width.
     * @param height Indicates the new height.
     * @since 1.0
     * @version 1.0
     */
    void Resize(int16_t width, int16_t height) override;

    /**
     * @brief Sets the x-coordinate for this view.
     *
     * @param x Indicates the x-coordinate to set.
     * @since 1.0
     * @version 1.0
     */
    void SetX(int16_t x) override;

    /**
     * @brief Sets the y-coordinate for this view.
     *
     * @param y Indicates the y-coordinate to set.
     * @since 1.0
     * @version 1.0
     */
    void SetY(int16_t y) override;

    /**
     * @brief Sets the width for this view.
     *
     * @param width Indicates the width to set.
     * @since 1.0
     * @version 1.0
     */
    void SetWidth(int16_t width) override;

    /**
     * @brief Sets the height for this view.
     *
     * @param height Indicates the height to set.
     * @since 1.0
     * @version 1.0
     */
    void SetHeight(int16_t height) override;

    /**
     * @brief Called before this view is drawn. This function is used to check whether the parent view of this view
     *        needs to be redrawn so that the drawing process is optimized.
     *
     * @param invalidatedArea Indicates the area to draw.
     * @return Returns <b>true</b> if the parent view needs to be redrawn; returns <b>false</b> otherwise.
     * @since 1.0
     * @version 1.0
     */
    bool OnPreDraw(Rect& invalidatedArea) const override;

    /**
     * @brief Called when this view is drawn.
     *
     * @param invalidatedArea Indicates the area to draw.
     * @since 1.0
     * @version 1.0
     */
    void OnDraw(BufferInfo& gfxDstBuffer, const Rect& invalidatedArea) override;

    /**
     * @brief Turn on camera when use this component.
     * 
     * @since 1.0
     * @version 1.0
    */
    void TurnOnCamera(void);

    /**
     * @brief Turn Off camera when exit this component.
     * 
     * @since 1.0
     * @version 1.0
    */
    void TurnOffCamera(void);
    
    /**
     * @brief Load camera data to buff_.
     *
     * @param buff Indicates the Pixels argb value to draw.
     * @since 1.0
     * @version 1.0
    */
    bool SetBuffer(uint32_t *buff,uint8_t color_mode);

private:
    uint32_t *buff_;
    
private:
    void Draw(BufferInfo& gfxDstBuffer, const Rect& invalidatedArea);
};
} // namespace OHOS
#endif // ENABLE_WINDOW
#endif // GRAPHIC_LITE_UI_SURFACE_VIEW_H
