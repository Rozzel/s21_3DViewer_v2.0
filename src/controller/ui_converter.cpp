/**
 * @file ui_converter.cpp
 * @brief Реализация промежуточного слоя для преобразования UI значений в
 * бизнес-значения
 */

#include "ui_converter.h"

namespace s21 {

double UIConverter::ConvertSliderToMoveValue(int slider_value) noexcept {
  return slider_value * kMoveScaleFactor;
}

double UIConverter::ConvertSliderToRotationValue(int slider_value) noexcept {
  return static_cast<double>(slider_value);
}

double UIConverter::ConvertSliderToScaleValue(int slider_value) noexcept {
  return std::pow(10.0, slider_value / 60.0) / 100.0;
}

double UIConverter::CalculateMoveDelta(double new_value,
                                       double current_value) noexcept {
  return new_value - current_value;
}

double UIConverter::CalculateRotationDelta(double new_value,
                                           double current_value) noexcept {
  return new_value - current_value;
}

double UIConverter::CalculateScaleDelta(double new_value,
                                        double current_value) noexcept {
  if (current_value <= 0.0) return new_value;
  return new_value / current_value;
}

double UIConverter::NormalizeAngle(double angle, double delta) noexcept {
  angle += delta * kAngleSensitivity;
  angle = std::fmod(angle + 360.0, 360.0);
  return (angle > 180.0) ? angle - 360.0 : angle;
}

bool UIConverter::IsSignificantChange(double delta) noexcept {
  return std::abs(delta) > kMinChangeDelta;
}

}  // namespace s21
