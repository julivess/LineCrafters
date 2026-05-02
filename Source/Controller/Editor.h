#pragma once
#include <list>
#include <memory>
#include <unordered_map>

#include "../AppearanceOptions.h"
#include "../Model/Constants.h"
#include "../Model/Picture.h"
#include "../Model/Rectangle.h"
#include "../Serializer/ISerializer.h"
#include "../View/IModelObserver.h"
#include "CommandInvoker.h"
#include "ITool.h"
#include "Zoom.h"

namespace controller
{
////////////////////////////////////////////////////////////////////////////////
//
/// Класс, выполняющий действия над моделью
/**
  Определяет операции, которые пользователь может осуществить над моделью
*/
////////////////////////////////////////////////////////////////////////////////
class Editor
{
private:
  std::shared_ptr<model::Picture> m_picture;                     ///< Указатель на модель
  std::list<std::unique_ptr<controller::ITool>> m_selectedTools; ///< Список используемых инструментов
  CommandInvoker m_commandInvoker;                               ///< Исполнитель команд
  controller::Zoom m_zoom;                                       ///< Данные о масштабе
  AppearanceOptions m_currentAppearance;                         ///< Текущий внешний вид фигур
  std::unordered_map<std::shared_ptr<model::IFigure>, std::shared_ptr<model::Rectangle>>
    m_selectedGroup;                                     ///< Массив выбранных фигур
  std::shared_ptr<model::IFigure> m_markFigure{nullptr}; ///< Фантомная фигура, которая подсвечивает точку
  bool m_markAsModified = false;                         ///< Наличиние несохраненных изменений
  /// Прекратить подсветку точки на плоскости
  void ClearMarkPoint();

public:
  /// Создание по модели
  Editor(std::shared_ptr<model::Picture>);
  /// Нельзя копировать
  Editor(const Editor &) = delete;
  /// Стандартное перемещение
  Editor(Editor &&) = default;
  /// Нельзя копировать
  Editor & operator=(const Editor &) = delete;
  /// Стандартный оператор перемещения
  Editor & operator=(Editor &&) = default;
  /// Деструктор
  ~Editor() = default;

  /// Добавление уже созданной фигуры в модель
  void AddFigure(std::shared_ptr<model::IFigure> figure);
  /// Добавление габарита фигуры в модель
  void SelectFigure(std::shared_ptr<model::IFigure>);
  /// Удаление габарита фигуры из модели
  void DeselectFigure(std::shared_ptr<model::IFigure>);
  /// Удаление фигуры из модели
  void DeleteFigure(std::shared_ptr<model::IFigure> figure);
  /// Добавление активного инструмента в список
  void AddTool(std::unique_ptr<ITool> && tool);
  /// Удаление активного инструмента из списка
  void DeleteTool(ToolType toolType);
  /// Получение списка инструментов
  auto & GetActiveTools() { return m_selectedTools; };
  /// Получение фигур в модели
  auto & GetModelFigures() { return m_picture->GetFigures(); }
  /// Уведомление об изменениях модели
  void NotifyModel() { m_picture->Notify(); };
  /// Добавление уже созданного наблюдателя в модель
  void AddObserver(std::shared_ptr<view::IModelObserver> obs);
  /// Удаление наблюдателя из модели
  void DeleteObserver(std::shared_ptr<view::IModelObserver> obs);
  /// Сохранение документа
  bool SaveDocument(const ISerializer & serializer, const std::string & path);
  /// Открыть документ
  bool OpenDocument(const ISerializer & serializer, const std::string & path);
  /// Получение текущего внешнего вида фигур
  const AppearanceOptions & GetCurrentAppearanceOptions() const { return m_currentAppearance; }
  /// Изменить текущий внешний вид фигур
  void SetCurrentAppearanceOptions(const AppearanceOptions & options);
  /// Начать запись мультикоманды
  void BeginMultiCommand() { m_commandInvoker.BeginMultiCommand(); }
  /// Закончить запись мультикоманды
  void EndMultiCommand() { m_commandInvoker.EndMultiCommand(); }
  /// Удалить мультикоманду
  void CancelMultiCommand() { m_commandInvoker.CancelMultiCommand(); };
  /// Доавить зум
  void SetZoom(const Zoom & zoom) { m_zoom = zoom; }
  /// Получить Zoom
  controller::Zoom & GetZoom() { return m_zoom; }
  /// Получить вершины привязки
  std::vector<model::Point> GetSnapVertices() { return m_picture->GetAllSnapVertices(); }
  /// Отменить последнюю команду и удалить из стека выполненных
  void UndoCommand() { m_commandInvoker.UndoCommand(); }
  /// Перевыполнить последнюю отменённую команду и добавить в стек выполненных
  void RedoCommand() { m_commandInvoker.RedoCommand(); }
  /// Выполнена минимум 1 команда
  bool IsEmptyDoneCommands() { return m_commandInvoker.IsEmptyDoneCommands(); }
  /// Отменена минимум 1 команда
  bool IsEmptyCancelCommands() { return m_commandInvoker.IsEmptyCancelCommands(); }
  /// Проверка пустоты выделенных фигур
  bool IsEmptySelectedFigures() const { return m_selectedGroup.empty(); };
  /// Проверка минимальности приближения
  bool IsMinimumScale() const { return IsEqual(m_zoom.m_scale, scale::c_minScale); };
  /// Проверка минимальности приближения
  bool IsMaximumScale() const { return IsEqual(m_zoom.m_scale, scale::c_maxScale); };
  /// Проверка минимальности приближения
  bool IsDefaultScale() const { return IsEqual(m_zoom.m_scale, scale::c_defaultScale); };
  /// Получить список выбранных фигур
  const std::unordered_map<std::shared_ptr<model::IFigure>, std::shared_ptr<model::Rectangle>> & GetSelectedGroup();
  /// Добавить выбранную фигуру в список
  void SetSelectedFigure(std::shared_ptr<model::IFigure> figure, std::shared_ptr<model::Rectangle> rect)
  {
    m_selectedGroup.insert({figure, rect});
  }
  /// Удалить выбранные фигуры
  void DeleteSelectedFigures();
  /// Переместить выбранные фигуры
  void MoveSelectedFigures(const model::Point delta);
  /// Подсветить точку на плоскости
  void SetMarkPoint(std::optional<model::Point> point);

  /// Проверить наличие несохраненных изменений
  bool IsDocumentModified() const { return m_markAsModified; }
  /// Сообщить о изменениях
  void MarkAsModified() { m_markAsModified = true; }
  /// Сообщить о сохранении изменений
  void MarkAsSave() {m_markAsModified = false; }
};

} // namespace controller
