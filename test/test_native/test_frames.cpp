// Unit tests for Santa Claus OLED animation project.
// These run on the desktop (native env) to verify frame data
// integrity and animation logic without needing hardware.

#include <unity.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "santa_frames.h"

// --- Constants matching main.cpp ---
#define TOTAL_FRAMES  16
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define FRAME_BYTES   (SCREEN_WIDTH * SCREEN_HEIGHT / 8)  // 1024

// ===================================================================
// Frame data integrity tests
// ===================================================================

void test_frame_array_has_correct_dimensions(void) {
    // Each frame should be exactly 1024 bytes (128x64 / 8)
    TEST_ASSERT_EQUAL(FRAME_BYTES, sizeof(santaFrames[0]));
    // There should be exactly 16 frames
    TEST_ASSERT_EQUAL(TOTAL_FRAMES * FRAME_BYTES, sizeof(santaFrames));
}

void test_frames_are_not_all_zero(void) {
    // At least one frame must contain non-zero data
    // (a fully blank animation would be a bug)
    int any_nonzero = 0;
    for (int f = 0; f < TOTAL_FRAMES; f++) {
        for (int b = 0; b < FRAME_BYTES; b++) {
            if (santaFrames[f][b] != 0x00) {
                any_nonzero = 1;
                break;
            }
        }
        if (any_nonzero) break;
    }
    TEST_ASSERT_TRUE_MESSAGE(any_nonzero,
        "All frames are blank (all zeros)");
}

void test_each_frame_has_content(void) {
    // Every individual frame should have at least some pixels set.
    for (int f = 0; f < TOTAL_FRAMES; f++) {
        int has_content = 0;
        for (int b = 0; b < FRAME_BYTES; b++) {
            if (santaFrames[f][b] != 0x00) {
                has_content = 1;
                break;
            }
        }
        char msg[64];
        snprintf(msg, sizeof(msg), "Frame %d is completely blank", f);
        TEST_ASSERT_TRUE_MESSAGE(has_content, msg);
    }
}

void test_frames_are_not_all_identical(void) {
    // An animation with all identical frames is likely a bug.
    int found_diff = 0;
    for (int f = 1; f < TOTAL_FRAMES; f++) {
        if (memcmp(santaFrames[0], santaFrames[f], FRAME_BYTES) != 0) {
            found_diff = 1;
            break;
        }
    }
    TEST_ASSERT_TRUE_MESSAGE(found_diff,
        "All 16 frames are identical – not a real animation");
}

// ===================================================================
// Animation counter logic tests
// ===================================================================

void test_frame_counter_wraps_at_total_frames(void) {
    // Simulate the loop logic from main.cpp
    int currentFrame = 0;
    for (int i = 0; i < TOTAL_FRAMES; i++) {
        currentFrame++;
        if (currentFrame >= TOTAL_FRAMES) {
            currentFrame = 0;
        }
    }
    // After exactly TOTAL_FRAMES iterations we should be back to 0
    TEST_ASSERT_EQUAL_INT(0, currentFrame);
}

void test_frame_counter_stays_in_bounds(void) {
    // Run through several full animation cycles
    int currentFrame = 0;
    for (int i = 0; i < TOTAL_FRAMES * 5; i++) {
        TEST_ASSERT_TRUE(currentFrame >= 0);
        TEST_ASSERT_TRUE(currentFrame < TOTAL_FRAMES);
        currentFrame++;
        if (currentFrame >= TOTAL_FRAMES) {
            currentFrame = 0;
        }
    }
}

void test_every_frame_index_is_visited(void) {
    // Ensure each frame 0..15 is visited exactly once per cycle
    int visited[TOTAL_FRAMES] = {0};
    int currentFrame = 0;
    for (int i = 0; i < TOTAL_FRAMES; i++) {
        visited[currentFrame]++;
        currentFrame++;
        if (currentFrame >= TOTAL_FRAMES) {
            currentFrame = 0;
        }
    }
    for (int f = 0; f < TOTAL_FRAMES; f++) {
        char msg[64];
        snprintf(msg, sizeof(msg), "Frame %d visited %d times (expected 1)",
                 f, visited[f]);
        TEST_ASSERT_EQUAL_INT_MESSAGE(1, visited[f], msg);
    }
}

// ===================================================================
// Unity required hooks
// ===================================================================

void setUp(void) {}
void tearDown(void) {}

// ===================================================================
// Test runner
// ===================================================================

int main(void) {
    UNITY_BEGIN();

    // Frame data integrity
    RUN_TEST(test_frame_array_has_correct_dimensions);
    RUN_TEST(test_frames_are_not_all_zero);
    RUN_TEST(test_each_frame_has_content);
    RUN_TEST(test_frames_are_not_all_identical);

    // Animation logic
    RUN_TEST(test_frame_counter_wraps_at_total_frames);
    RUN_TEST(test_frame_counter_stays_in_bounds);
    RUN_TEST(test_every_frame_index_is_visited);

    return UNITY_END();
}
