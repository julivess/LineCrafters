#pragma once

namespace model
{
/// Предварительное объявление
class Dot;
class Line;
class Rectangle;
class BrokenLine;
////////////////////////////////////////////////////////////////////////////////
//
///  Задавает интерфейс для посетителя(Visitor)
/**
   Позволяет добавлять новые операции к объектам фигур без изменения их класса
*/
////////////////////////////////////////////////////////////////////////////////
class IFigureVisitor
{
public:
  virtual void Visit(const Dot & dot) = 0;
  virtual void Visit(const Line & line) = 0;
  virtual void Visit(const Rectangle & rect) = 0;
  virtual void Visit(const BrokenLine & brokenLine) = 0;
  virtual ~IFigureVisitor() = default;
};
} // namespace model
