#ifndef UI_CONVERTER_H
#define UI_CONVERTER_H

/**
 * @file ui_converter.h
 * @brief Промежуточный слой для преобразования UI значений в бизнес-значения
 */

#include <cmath>

namespace s21 {

/**
 * @brief Структура для хранения состояния трансформаций
 *
 * Содержит текущие значения всех трансформаций объекта,
 * используется для вычисления дельт при изменении слайдеров.
 */
struct TransformState {
  double move_x = 0.0;  ///< Смещение по оси X в единицах модели
  double move_y = 0.0;  ///< Смещение по оси Y в единицах модели
  double move_z = 0.0;  ///< Смещение по оси Z в единицах модели
  double rotate_x = 0.0;  ///< Угол поворота вокруг оси X в градусах
  double rotate_y = 0.0;  ///< Угол поворота вокруг оси Y в градусах
  double rotate_z = 0.0;  ///< Угол поворота вокруг оси Z в градусах
  double scale = 1.0;  ///< Коэффициент масштабирования
};

/**
 * @brief Утилитарный класс для преобразования значений пользовательского
 * интерфейса
 *
 * Класс UIConverter обеспечивает разделение между представлением и моделью,
 * инкапсулируя логику преобразования значений слайдеров в значения модели.
 * Это позволяет сохранить модель чистой от UI-специфичного кода.
 *
 * @details Все методы статические, класс служит namespace для утилитарных
 * функций.
 */
class UIConverter {
 public:
  /**
   * @brief Преобразует значение слайдера перемещения в единицы модели
   *
   * @param slider_value Значение слайдера (обычно от -100 до 100)
   * @return Значение смещения в единицах модели
   */
  static double ConvertSliderToMoveValue(int slider_value) noexcept;

  /**
   * @brief Преобразует значение слайдера поворота в градусы
   *
   * @param slider_value Значение слайдера (обычно от -180 до 180)
   * @return Угол поворота в градусах
   */
  static double ConvertSliderToRotationValue(int slider_value) noexcept;

  /**
   * @brief Преобразует значение слайдера масштаба в коэффициент масштабирования
   *
   * Использует экспоненциальное распределение для равномерной чувствительности:
   * rate = 10^(slider_value/60) / 100
   *
   * @param slider_value Значение слайдера (обычно от 0 до 200)
   * @return Коэффициент масштабирования
   */
  static double ConvertSliderToScaleValue(int slider_value) noexcept;

  /**
   * @brief Вычисляет дельту перемещения между текущим и новым значением
   *
   * @param new_value Новое значение перемещения
   * @param current_value Текущее значение перемещения
   * @return Дельта для применения трансформации
   */
  static double CalculateMoveDelta(double new_value,
                                   double current_value) noexcept;

  /**
   * @brief Вычисляет дельту поворота между текущим и новым значением
   *
   * @param new_value Новое значение поворота
   * @param current_value Текущее значение поворота
   * @return Дельта для применения трансформации
   */
  static double CalculateRotationDelta(double new_value,
                                       double current_value) noexcept;

  /**
   * @brief Вычисляет коэффициент изменения масштаба
   *
   * @param new_value Новое значение масштаба
   * @param current_value Текущее значение масштаба
   * @return Коэффициент для применения трансформации
   */
  static double CalculateScaleDelta(double new_value,
                                    double current_value) noexcept;

  /**
   * @brief Нормализует угол в диапазон [-180, 180]
   *
   * @param angle Угол для нормализации
   * @param delta Приращение угла
   * @return Нормализованный угол
   */
  static double NormalizeAngle(double angle, double delta) noexcept;

  /**
   * @brief Проверяет, является ли изменение значимым для обновления
   *
   * @param delta Дельта изменения
   * @return true если изменение значимо
   */
  static bool IsSignificantChange(double delta) noexcept;

 private:
  // === Константы для UI преобразований ===
  static constexpr double kMoveScaleFactor =
      0.01;  ///< Коэффициент масштабирования перемещения
  static constexpr double kAngleSensitivity =
      0.5;  ///< Чувствительность поворота мыши
  static constexpr double kMinChangeDelta =
      0.001;  ///< Минимальная дельта для обновления

  // Удаляем возможность создания экземпляров
  UIConverter() = delete;
  ~UIConverter() = delete;
  UIConverter(const UIConverter&) = delete;
  UIConverter& operator=(const UIConverter&) = delete;
  UIConverter(UIConverter&&) = delete;
  UIConverter& operator=(UIConverter&&) = delete;
};

}  // namespace s21

#endif  // UI_CONVERTER_H
