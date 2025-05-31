// Copyright 2025 Valegrl
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//    http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.


#include "image_processing.hpp"
#include <gtest/gtest.h>


/**
 * @test RedChannelConversion
 * @brief Tests red channel extraction method
 * 
 * Validates that the red channel method correctly extracts only the red component
 * from an RGB pixel, setting the grayscale value to the red channel value.
 * 
 * @details
 * - Input: Pure red pixel (255, 0, 0)
 * - Method: GrayscaleMethod::RedChannel
 * - Expected: Grayscale value = 255 (red component)
 */
TEST(GrayscaleTest, RedChannelConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 0, 0}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RedChannel, result);
    EXPECT_EQ(result[0][0], 255); // Red channel only
}

/**
 * @test LuminosityConversion
 * @brief Tests perceptual luminosity-based conversion
 * 
 * Validates the luminosity method which uses weighted RGB coefficients
 * based on human visual perception (0.21*R + 0.72*G + 0.07*B).
 * 
 * @details
 * - Input: White pixel (255, 255, 255)
 * - Method: GrayscaleMethod::Luminosity
 * - Expected: Should remain maximum grayscale value (255)
 */
TEST(GrayscaleTest, LuminosityConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 255, 255}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    int max = 255;
    EXPECT_EQ(result[0][0], static_cast<int>(0.21 * max + 0.72 * max + 0.07 * max)); // White pixel, should remain max gray
}

/**
 * @test AverageConversion
 * @brief Tests arithmetic mean conversion method
 * 
 * Validates that the average method correctly computes the arithmetic mean
 * of RGB components: (R + G + B) / 3
 * 
 * @details
 * - Input: RGB pixel (30, 90, 150)
 * - Method: GrayscaleMethod::Average
 * - Expected: (30 + 90 + 150) / 3 = 90
 */
TEST(GrayscaleTest, AverageConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{30, 90, 150}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Average, result);
    EXPECT_EQ(result[0][0], (30 + 90 + 150) / 3); // Arithmetic mean
}
