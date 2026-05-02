#pragma once

#include <memory>

#include "../Model/IFigure.h"

namespace view
{

////////////////////////////////////////////////////////////////////////////////
//
/// Интерфейс наблюдателя модели
/**
  Интерфейс IModelObserver определяет базовый метод для получения уведомлений об изменениях модели.
 */
////////////////////////////////////////////////////////////////////////////////
class IModelObserver
{
public:
  /// Виртуальный деструктор
  virtual ~IModelObserver() = default;
  /// Уведомление об изменении модели
  virtual void Update(const std::vector<std::shared_ptr<model::IFigure>> & figures) = 0;
};

} // namespace view
