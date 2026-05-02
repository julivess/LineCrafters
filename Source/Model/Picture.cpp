#include "Picture.h"


//-----------------------------------------------------------------------------
/**
  Добавить наблюдателя для информирования об изменениях.
  \param obs Умный указатель на наблюдатель.
 */
//---
void model::Picture::Attach(std::shared_ptr<view::IModelObserver> obs)
{
  m_observers.push_back(obs);
}

//-----------------------------------------------------------------------------
/**
  Принимает умный указатель на наблюдатель, который требуется удалить.
  \param obs Умный указатель на наблюдатель.
 */
//---
void model::Picture::Detach(std::shared_ptr<view::IModelObserver> obsToDelete)
{
  std::erase_if(m_observers, [&obsToDelete](const std::shared_ptr<view::IModelObserver> & obs) { return obs == obsToDelete; });
}

//-----------------------------------------------------------------------------
/**
  Для каждого наблюдателя вызывается метод Update, которому передается текущий список фигур.
 */
//---
void model::Picture::Notify()
{
  for (const auto & obs : m_observers)
  {
    obs->Update(m_figures);
  }
}

//-----------------------------------------------------------------------------
/**
  Возвращает вектор умных указателей на фигуры, хранящиеся в модели.
  \return Вектор умных указателей на объекты IFigure.
 */
//---
const std::vector<std::shared_ptr<model::IFigure>> & model::Picture::GetFigures() const
{
  return m_figures;
}

//-----------------------------------------------------------------------------
/**
  Добавляет фигуру в вектор фигур модели и уведомляет наблюдателей об изменениях.
  \param figure Умный указатель на фигуру, которую необходимо добавить.
 */
//---
void model::Picture::AddFigure(std::shared_ptr<IFigure> figure)
{
  m_figures.push_back(figure);
  Notify();
}

//-----------------------------------------------------------------------------
/**
  Удаляет фигуру из вектора фигур модели и уведомляет наблюдателей об изменениях.
  \param figureToDelete Умный указатель на фигуру, которую необходимо удалить.
 */
//---
void model::Picture::DeleteFigure(std::shared_ptr<IFigure> figureToDelete)
{
  size_t erasedCount =
    std::erase_if(m_figures, [&figureToDelete](const std::shared_ptr<IFigure> & figure) { return figure == figureToDelete; });

  if (erasedCount > 0)
  {
    Notify();
  }
}

//-----------------------------------------------------------------------------
/**
  Получение вершин привязок из фигур модели. 
  \return Вектор вершин, к которым можно привязаться.
 */
//---
std::vector<model::Point> model::Picture::GetAllSnapVertices() const
{
  std::vector<model::Point> snapPoints;

  for (const auto & figure : m_figures)
  {
    if (figure->GetAvailableSnap())
    {
      const std::vector<model::Point> & vertices = figure->GetVertices();
      snapPoints.insert(snapPoints.end(), vertices.begin(), vertices.end());
    }
  }
  return snapPoints;
}
