#include <gtest/gtest.h>

#include "runtime/function/ui/ui_button.h"
#include "runtime/function/ui/ui_input_router.h"

namespace {
    using namespace dodoe;

    TEST(UIInputRouter, RoutesClickAndReportsConsumption) {
        UIButton button;
        button.setSize(Vector2f(100.0f, 40.0f));
        UIInputRouter router;
        router.setRoot(&button);

        Int click_count = 0;
        button.on_click = [&click_count]() { ++click_count; };

        EXPECT_TRUE(router.processMouseMove(Vector2f(20.0f, 20.0f)));
        EXPECT_TRUE(router.processMouseDown(Vector2f(20.0f, 20.0f)));
        EXPECT_TRUE(router.processMouseUp(Vector2f(20.0f, 20.0f)));
        EXPECT_EQ(click_count, 1);
    }

    TEST(UIInputRouter, CapturesPressUntilReleaseOutsideWithoutClicking) {
        UIButton button;
        button.setSize(Vector2f(100.0f, 40.0f));
        UIInputRouter router;
        router.setRoot(&button);

        Int click_count = 0;
        button.on_click = [&click_count]() { ++click_count; };

        EXPECT_TRUE(router.processMouseDown(Vector2f(20.0f, 20.0f)));
        EXPECT_TRUE(router.processMouseMove(Vector2f(120.0f, 20.0f)));
        EXPECT_TRUE(router.processMouseUp(Vector2f(120.0f, 20.0f)));
        EXPECT_EQ(click_count, 0);
        EXPECT_FALSE(button.isPressed());
    }

    TEST(UIInputRouter, DoesNotConsumeEventsOutsideInteractiveElements) {
        UIButton button;
        button.setSize(Vector2f(100.0f, 40.0f));
        UIInputRouter router;
        router.setRoot(&button);

        EXPECT_FALSE(router.processMouseMove(Vector2f(120.0f, 20.0f)));
        EXPECT_FALSE(router.processMouseDown(Vector2f(120.0f, 20.0f)));
        EXPECT_FALSE(router.processMouseUp(Vector2f(120.0f, 20.0f)));
        EXPECT_FALSE(router.processScroll(Vector2f(120.0f, 20.0f), 1.0f));
    }
}
