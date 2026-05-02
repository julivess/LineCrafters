#pragma once
#include <functional>
#include <unordered_map>

#include "CreateBrokenLineTool.h"
#include "CreateDotTool.h"
#include "CreateLineTool.h"
#include "CreateRectangleByCenterRightUpTool.h"
#include "CreateRectangleByVerticesTool.h"
#include "Editor.h"
#include "ITool.h"
#include "SelectedGroupTool.h"
#include "ZoomTool.h"
#include "MoveTool.h"

namespace controller
{
////////////////////////////////////////////////////////////////////////////////
//
/// Фабрика инструментов для создания инструментов
/**
  Класс ToolFactory позволяет создавать инструменты на основе типа инструмента. 
*/
////////////////////////////////////////////////////////////////////////////////
class ToolFactory
{
public:
  using ToolCreator = std::function<std::unique_ptr<ITool>()>;
  /// Конструктор фабрики инструментов.
  ToolFactory(std::shared_ptr<Editor> editor);
  /// Создание инструмента по типу.
  std::unique_ptr<ITool> createTool(ToolType type);

private:
  std::unordered_map<ToolType, ToolCreator> m_creators; ///< Словарь функций-создателей инструментов
};
} // namespace controller
