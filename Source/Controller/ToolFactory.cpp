#include "ToolFactory.h"


//-----------------------------------------------------------------------------
/**
  Инициализирует  m_creators, связывая каждый тип инструмента с соответствующей лямбда-функцией,
  которая создает экземпляр инструмента.
  \param editor Умный указатель на Editor.
*/
//---
controller::ToolFactory::ToolFactory(std::shared_ptr<Editor> editor)
{
  m_creators = {{ToolType::DotTool,
                 [editor]()
                 {
                   return std::make_unique<CreateDotTool>(editor);
                 }},
                {ToolType::LineTool,
                 [editor]()
                 {
                   return std::make_unique<CreateLineTool>(editor);
                 }},
                {ToolType::RectangleByCenterRightUpTool,
                 [editor]()
                 {
                   return std::make_unique<CreateRectangleByCenterRightUpTool>(editor);
                 }},
                {ToolType::RectangleByVerticesTool,
                 [editor]()
                 {
                   return std::make_unique<CreateRectangleByVerticesTool>(editor);
                 }},
                {ToolType::ZoomTool,
                 [editor]()
                 {
                   return std::make_unique<ZoomTool>(editor);
                 }},
                {ToolType::MoveTool,
                 [editor]()
                 {
                   return std::make_unique<MoveTool>(editor);
                 }},
                {ToolType::BrokenLineTool, [editor]()
                 {
                   return std::make_unique<CreateBrokenLineTool>(editor);
                 }}};
}

//-----------------------------------------------------------------------------
/**
  На основе переданного типа инструмента ищет соответствующую функцию-создатель и возвращает
  умный указатель на созданный инструмент.
  \param ToolType Тип инструмента.
  \return Уникальный указатель на объект ITool, если инструмент найден, иначе nullptr.
*/
//---
std::unique_ptr<controller::ITool> controller::ToolFactory::createTool(ToolType type)
{
  auto it = m_creators.find(type);
  if (it != m_creators.end())
  {
    return it->second();
  }
  return nullptr;
}
