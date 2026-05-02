#pragma once

#include <vector>

#include "BaseFigure.h"
#include "IFigureVisitor.h"
#include "optional"
#include "Point.h"


namespace model
{

////////////////////////////////////////////////////////////////////////////////
//
/// Класс ломаной (фигуры)
/**
  Представляет фигуру "ломаная", хранящую координаты в примитиве отрезка.
  Реализует интерфейс IFigure.
 */
////////////////////////////////////////////////////////////////////////////////
class BrokenLine : public BaseFigure
{
private:
  std::vector<model::Point> m_vertices; ///< Вершины ломаной

public:
  /// Конструктор с параметром.
  BrokenLine(const std::vector<model::Point> & points);

  /// Получение типа фигуры
  virtual FigureType GetType() const override { return FigureType::BrokenLine; }
  /// Получение списка примитивов
  virtual std::vector<std::shared_ptr<primitives::IPrimitive>> GetPrimitives() const override;
  /// Прием посетителя
  virtual void Accept(IFigureVisitor & visitor) const override;
  /// Переместить ломаную
  virtual void Move(const Point & delta) override;
  /// Клонирование ломанной
  virtual std::shared_ptr<IFigure> Clone() const override;

  /// Добавить вершину в конец
  void PushVertex(const model::Point & point);
  /// Удалить последнюю вершину
  void PopVertex();
  /// Получить последнюю вершину ломаной
  std::optional<model::Point> GetVertex(size_t index) const;
  /// Изменить последнюю вершину ломаной
  void SetVertex(size_t index, const model::Point & point);
  /// Получить вектор вершин
  virtual std::vector<model::Point> GetVertices() const override { return m_vertices; }
  /// Получить размер ломаной
  size_t GetVerticesCount() const { return m_vertices.size(); }
};

} // namespace model
