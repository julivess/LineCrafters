#pragma once
#include <memory>
#include <vector>

#include "../View/IModelObserver.h"
#include "IFigure.h"
#include "Point.h"

namespace model
{

////////////////////////////////////////////////////////////////////////////////
//
/// Класс Picture.
/**
  Класс Picture хранит фигуры и наблюдателей.
  Класс представляет модель. Содержит фигуры и наблюдателей.
  При изменении, добавлении, удалении фигур, вызывается уведомление наблюдателей.
 */
////////////////////////////////////////////////////////////////////////////////
class Picture
{
private:
  std::vector<std::shared_ptr<model::IFigure>> m_figures;         ///< Вектор фигур модели
  std::vector<std::shared_ptr<view::IModelObserver>> m_observers; ///< Вектор наблюдателей модели

public:
  /// Добавление наблюдателя к модели
  void Attach(std::shared_ptr<view::IModelObserver> obs);
  /// Удаление наблюдателя из модели
  void Detach(std::shared_ptr<view::IModelObserver> obs);

  /// Уведомление всех наблюдателей об изменениях в модели
  void Notify();

  /// Получение списка фигур
  const std::vector<std::shared_ptr<model::IFigure>> & GetFigures() const;

  /// Добавление фигуры в модель
  void AddFigure(std::shared_ptr<model::IFigure> figure);
  /// Удаление фигуры из модели
  void DeleteFigure(std::shared_ptr<model::IFigure> figure);

  /// Получение вершин привязок
  std::vector<model::Point> GetAllSnapVertices() const;
};

} // namespace model
