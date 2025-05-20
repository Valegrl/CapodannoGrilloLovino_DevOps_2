#include "image_processing.hpp"
#include <gtest/gtest.h>
#include "../src/working_image_conversion.cpp"

TEST(GrayscaleTest, LightnessConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{30, 90, 150}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]); // Lightness method
}

TEST(GrayscaleTest, LightnessBlack) {
    // R=G=B=0 → (0 + 0)/2 = 0
    std::vector<std::vector<std::array<int,3>>> image = {{{0, 0, 0}}};
    std::vector<std::vector<int>> result, expected;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, expected);
    EXPECT_EQ(result[0][0], expected[0][0]);
}

TEST(GrayscaleTest, LightnessWhite) {
    // R=G=B=255 → (255 + 255)/2 = 255
    std::vector<std::vector<std::array<int,3>>> image = {{{255, 255, 255}}};
    std::vector<std::vector<int>> result, expected;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, expected);
    EXPECT_EQ(result[0][0], expected[0][0]);
}

TEST(GrayscaleTest, AverageConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{30, 90, 150}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Average, result);
    EXPECT_EQ(result[0][0], (30 + 90 + 150) / 3); // Arithmetic mean
}

TEST(GrayscaleTest, AveragePureRed) {
    // R=255, G=B=0  →  avg = (255+0+0)/3 = 85
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 0, 0}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Average, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::BlueChannel, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

TEST(GrayscaleTest, AveragePureGreen) {
    // G=255, R=B=0  →  avg = (0+255+0)/3 = 85
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 255, 0}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Average, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::BlueChannel, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

TEST(GrayscaleTest, AveragePureBlue) {
    // B=255, R=G=0  →  avg = (0+0+255)/3 = 85
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 0, 255}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Average, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::BlueChannel, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

TEST(GrayscaleTest, LuminosityConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 255, 255}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    EXPECT_EQ(result[0][0], 255); // White pixel, should remain max gray
}

TEST(GrayscaleTest, LuminosityPureRed) {
    // R=100, G=0, B=0 → gray = int(0.21*100 + 0.72*0 + 0.07*0) = 21
    std::vector<std::vector<std::array<int,3>>> image = {{{100, 0, 0}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

TEST(GrayscaleTest, LuminosityPureGreen) {
    // R=0, G=100, B=0 → gray = int(0.21*0 + 0.72*100 + 0.07*0) = 72
    std::vector<std::vector<std::array<int,3>>> image = {{{0, 100, 0}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

TEST(GrayscaleTest, LuminosityPureBlue) {
    // R=0, G=0, B=100 → gray = int(0.21*0 + 0.72*0 + 0.07*100) = 7
    std::vector<std::vector<std::array<int,3>>> image = {{{0, 0, 100}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

TEST(GrayscaleTest, RootMeanSquareConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{30, 90, 150}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]); // RootMeanSquare method
}

TEST(GrayscaleTest, RootMeanSquarePureRed) {
    // R=255, G=B=0
    std::vector<std::vector<std::array<int,3>>> image = {{{255, 0, 0}}};
    std::vector<std::vector<int>> result, correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

TEST(GrayscaleTest, RootMeanSquarePureGreen) {
    // R=B=0, G=255
    std::vector<std::vector<std::array<int,3>>> image = {{{0, 255, 0}}};
    std::vector<std::vector<int>> result, correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

TEST(GrayscaleTest, RootMeanSquarePureBlue) {
    // R=G=0, B=255
    std::vector<std::vector<std::array<int,3>>> image = {{{0, 0, 255}}};
    std::vector<std::vector<int>> result, correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

TEST(GrayscaleTest, RedChannelConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 0, 0}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RedChannel, result);
    EXPECT_EQ(result[0][0], 255); // Red channel only
}

TEST(GrayscaleTest, GreenChannelConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 255, 0}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::GreenChannel, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::GreenChannel, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]); // GreenChannel method
}

TEST(GrayscaleTest, BlueChannelConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 0, 255}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::BlueChannel, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::BlueChannel, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]); // BlueChannel method
}

TEST(GrayscaleTest, DimensionConversion) {
    int dim = 100;
    std::vector<std::vector<std::array<int, 3>>> image(dim, std::vector<std::array<int, 3>>(dim, {255, 255, 255}));
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, dim, dim, GrayscaleMethod::Lightness, result);
    // Check dimensions of result and correct_result
    EXPECT_EQ(result.size(), dim); // Check row count
    EXPECT_EQ(result[0].size(), dim); // Check column count
}
