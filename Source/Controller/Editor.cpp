#include "Editor.h"

#include "../Model/Dot.h"
#include "../Serializer/JsonSerializator.h"
#include "../Serializer/XmlSerializator.h"
#include "CommandAddFigure.h"
#include "CommandDeleteFigure.h"
#include "CommandMoveFigure.h"
#include "MultiCommand.h"
#include "SelectedGroupTool.h"
#include "SelectFigureCommands.h"
#include "ToolFactory.h"


//-----------------------------------------------------------------------------
/**
  Конструктор контроллера по указателю на модель.
*/
//---
controller::Editor::Editor(std::shared_ptr<model::Picture> picture)
  : m_picture{picture}
  , m_selectedTools{}
  , m_commandInvoker{m_picture}
  , m_selectedGroup{}
{
  m_selectedTools.push_back(std::make_unique<SelectedGroupTool>(*this, m_selectedGroup));
}


//-----------------------------------------------------------------------------
/**
  Добавление фигуры по указателю, путем создания команды на добавления и её выполнения.
  \param figure Указатель на добавляемую фигуру.
*/
//---
void controller::Editor::AddFigure(std::shared_ptr<model::IFigure> figure)
{
  m_commandInvoker.ExecuteCommand(std::make_unique<controller::CommandAddFigure>(figure));
  MarkAsModified();
}


//-----------------------------------------------------------------------------
/**
  Добавление габарита фигуры в модель и контроль состояния контейнера выбранных фигур.
  \param figure Указатель на добавляемую фигуру.
*/
//---
void controller::Editor::SelectFigure(std::shared_ptr<model::IFigure> figure)
{
  m_commandInvoker.ExecuteCommand(std::make_unique<controller::CommandSelectFigure>(figure, m_selectedGroup));
}


//-----------------------------------------------------------------------------
/**
  Удаление габарита фигуры из модели и контроль состояния контейнера выбранных фигур.
  \param figure Указатель на добавляемую фигуру.
*/
//---
void controller::Editor::DeselectFigure(std::shared_ptr<model::IFigure> figure)
{
  m_commandInvoker.ExecuteCommand(std::make_unique<controller::CommandDeselectFigure>(figure, m_selectedGroup));
}


//-----------------------------------------------------------------------------
/**
  Удаление фигуры по указателю.
  \param figure Указатель на удаляемую фигуру.
*/
//---
void controller::Editor::DeleteFigure(std::shared_ptr<model::IFigure> figure)
{
  m_commandInvoker.ExecuteCommand(std::make_unique<controller::CommandDeleteFigure>(figure));
  MarkAsModified();
}


//-----------------------------------------------------------------------------
/**
  Добавление активного инструмента в список.
  \param tool Указатель на добавляемый инструмент.
*/
//---
void controller::Editor::AddTool(std::unique_ptr<ITool> && tool)
{
  m_selectedTools.push_back(std::move(tool));
}


//-----------------------------------------------------------------------------
/**
  Удаление активного инструмента из списка.
  \param toolType Тип инструмента
*/
//---
void controller::Editor::DeleteTool(ToolType toolType)
{
  std::erase_if(m_selectedTools, [&toolType](std::unique_ptr<ITool> & tool) { return (tool->GetType() == toolType); });
}


//-----------------------------------------------------------------------------
/**
  Добавление наблюдателя по указателю.
  \param obs Указатель на наблюдатель.
*/
//---
void controller::Editor::AddObserver(std::shared_ptr<view::IModelObserver> obs)
{
  m_picture->Attach(obs);
}


//-----------------------------------------------------------------------------
/**
  Удаление наблюдателя по указателю.
  \param obs Указатель на наблюдатель.
*/
//---
void controller::Editor::DeleteObserver(std::shared_ptr<view::IModelObserver> obs)
{
  m_picture->Detach(obs);
}


//-----------------------------------------------------------------------------
/**
  Сохранение документа 
  \param serializer сериализатор.
  \param type тип файла
*/
//---
bool controller::Editor::SaveDocument(const ISerializer & serializator, const std::string & path)
{
  return serializator.Write(path, *m_picture);
}


//-----------------------------------------------------------------------------
/**
  Открыть документ
  \param serializer сериализатор.
  \param type тип файла
*/
//---
bool controller::Editor::OpenDocument(const ISerializer & serializator, const std::string & path)
{
  if (serializator.Read(path, *m_picture)) {
    NotifyModel();
    return true;
  }
  return false;
}


//-----------------------------------------------------------------------------
/**
  Изменение текущего внешнего вида фигур.
  \param options Параметры внешнего вида фигур.
*/
//---
void controller::Editor::SetCurrentAppearanceOptions(const AppearanceOptions & options)
{
  for (auto & tool : m_selectedTools)
  {
    if (tool)
    {
      tool->AppearanceOptionsChanged(options);
    }
  }
  m_currentAppearance = options;
  m_picture->Notify();
  MarkAsModified();
}


//-----------------------------------------------------------------------------
/**
  Удаление выбранных фигур
*/
//---
void controller::Editor::DeleteSelectedFigures()
{
  BeginMultiCommand();
  for (auto && [figure, figureRect] : m_selectedGroup)
  {
    DeselectFigure(figure);
    DeleteFigure(figure);
  }
  EndMultiCommand();
}

//-----------------------------------------------------------------------------
/**
  Получить группу выделенных фигур
*/
//---
const std::unordered_map<std::shared_ptr<model::IFigure>, std::shared_ptr<model::Rectangle>> & controller::Editor::
  GetSelectedGroup()
{
  return m_selectedGroup;
}


//-----------------------------------------------------------------------------
/**
  Перемещение выбранных фигур
  \ param delta - на сколько нужно сместить фигуру
*/
//---->
void controller::Editor::MoveSelectedFigures(const model::Point delta)
{
  for (auto & figure : m_selectedGroup)
  {
    m_commandInvoker.ExecuteCommand(std::make_unique<controller::CommandMoveFigure>(figure.first, delta));
    m_commandInvoker.ExecuteCommand(std::make_unique<controller::CommandMoveFigure>(figure.second, delta));
    MarkAsModified();
  }
}

//-----------------------------------------------------------------------------
/**
  Отметить точку на плоскости.
  \param point Точка, которую следует выделить.
*/
//---
void controller::Editor::SetMarkPoint(std::optional<model::Point> point)
{
  ClearMarkPoint();
  if (point.has_value())
  {
    m_markFigure = std::make_shared<model::Dot>(point->m_x, point->m_y);
    m_markFigure->SetColor(options::c_markColor);
    m_markFigure->SetThickness(options::c_markThickness);
    m_markFigure->SetAvailableSnap(false);
    m_picture->AddFigure(m_markFigure);
  }
}


//-----------------------------------------------------------------------------
/**
  Снять отметку точки.
*/
//---
void controller::Editor::ClearMarkPoint()
{
  if (m_markFigure)
  {
    m_picture->DeleteFigure(m_markFigure);
    m_markFigure.reset();
  }
}
