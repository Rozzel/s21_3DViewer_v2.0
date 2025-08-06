/**
 * @file controller.cpp
 * @brief Реализация контроллера для 3D Viewer приложения
 */

#include "controller.h"

#include <QFileInfo>

#include "ui_converter.h"

namespace s21 {

Controller::Controller(QObject* parent)
    : QObject(parent), model_(&Model::GetInstance()) {}

void Controller::LoadModel(const QString& file_path) {
  std::string std_file_path = file_path.toStdString();

  model_->SetFileName(std_file_path);
  model_->Parser();

  int error_code = model_->GetError();
  if (error_code != 0) {
    emit ModelLoadError(GetErrorMessage_(error_code));
  } else {
    EmitModelData_(QFileInfo(file_path).fileName());
  }
}

void Controller::TransformModel(int strategy_type, double value, int axis) {
  transformation_t transform_axis = static_cast<transformation_t>(axis);
  model_->Transform(strategy_type, value, transform_axis);

  const auto& vertex_index = model_->GetVertexIndex();
  const auto& vertex_coord = model_->GetVertexCoord();
  emit ModelTransformed(vertex_index, vertex_coord);
}

QString Controller::GetErrorMessage_(int error_code) const {
  switch (error_code) {
    case kFileWrongExtension:
      return "Неверное расширение файла. Ожидается .obj";
    case kFailedToOpen:
      return "Не удалось открыть файл";
    case kIncorrectData:
      return "Некорректные данные в файле";
    default:
      return "Неизвестная ошибка";
  }
}

void Controller::EmitModelData_(const QString& filename) {
  const auto& vertex_index = model_->GetVertexIndex();
  const auto& vertex_coord = model_->GetVertexCoord();

  int vertex_count = vertex_coord.size() / 3;
  int edge_count = vertex_index.size() / 2;

  emit ModelLoaded(vertex_index, vertex_coord, filename, vertex_count,
                   edge_count);
}

void Controller::HandleSliderValueChange(int transform_type, int axis,
                                         int slider_value,
                                         TransformState& state_ref) {
  double new_value = 0.0;
  double current_value = 0.0;
  double delta = 0.0;

  // Получаем текущее значение из состояния
  switch (transform_type) {
    case kMove:
      switch (axis) {
        case kX:
          current_value = state_ref.move_x;
          break;
        case kY:
          current_value = state_ref.move_y;
          break;
        case kZ:
          current_value = state_ref.move_z;
          break;
      }
      new_value = UIConverter::ConvertSliderToMoveValue(slider_value);
      delta = UIConverter::CalculateMoveDelta(new_value, current_value);
      break;

    case kRotate:
      switch (axis) {
        case kX:
          current_value = state_ref.rotate_x;
          break;
        case kY:
          current_value = state_ref.rotate_y;
          break;
        case kZ:
          current_value = state_ref.rotate_z;
          break;
      }
      new_value = UIConverter::ConvertSliderToRotationValue(slider_value);
      delta = UIConverter::CalculateRotationDelta(new_value, current_value);
      break;

    case kScale:
      current_value = state_ref.scale;
      new_value = UIConverter::ConvertSliderToScaleValue(slider_value);
      if (current_value == 0.0) current_value = 1.0;
      delta = UIConverter::CalculateScaleDelta(new_value, current_value);
      break;

    default:
      return;
  }

  // Проверяем значимость изменения
  if (UIConverter::IsSignificantChange(delta)) {
    // Обновляем состояние
    switch (transform_type) {
      case kMove:
        switch (axis) {
          case kX:
            state_ref.move_x = new_value;
            break;
          case kY:
            state_ref.move_y = new_value;
            break;
          case kZ:
            state_ref.move_z = new_value;
            break;
        }
        break;
      case kRotate:
        switch (axis) {
          case kX:
            state_ref.rotate_x = new_value;
            break;
          case kY:
            state_ref.rotate_y = new_value;
            break;
          case kZ:
            state_ref.rotate_z = new_value;
            break;
        }
        break;
      case kScale:
        state_ref.scale = new_value;
        break;
    }

    // Применяем трансформацию к модели
    TransformModel(transform_type, delta, axis);
  }
}

void Controller::ProcessSliderChange(int transform_type, int axis,
                                     int slider_value,
                                     TransformState& state_ref) {
  HandleSliderValueChange(transform_type, axis, slider_value, state_ref);
}

}  // namespace s21
