#pragma once
#include <optional>
#include <QButtonGroup>
#include <QFileDialog>
#include <QMouseEvent>
#include <QtWidgets/QMainWindow>

#include "Controller/CommandInvoker.h"
#include "Controller/Editor.h"
#include "Controller/ZoomTool.h"
#include "ui_LineCrafters.h"
#include "View/PaintArea.h"
#include "View/UserMouseAction.h"

////////////////////////////////////////////////////////////////////////////////
//
/// Главное окно графического редактора.
/**
  Класс наследует QMainWindow и отвечает за инициализацию пользовательского интерфейса.
 */
////////////////////////////////////////////////////////////////////////////////
class LineCrafters : public QMainWindow
{
  Q_OBJECT
private:
  Ui::LineCraftersClass ui;                     ///< Объект интерфейса, сгенерированного Qt Designer.
  std::shared_ptr<view::PaintArea> m_paintArea; ///< Указатель на область для рисования.
  std::shared_ptr<controller::Editor> m_editor; ///< Указатель на контроллер.

  QButtonGroup m_figureButtons;      ///< Группа кнопок создания фигур.
  QAbstractButton * m_pressedButton; ///< Нажатая кнопка.

  QAction * m_actionRectangleByCenterRightUp{nullptr}; ///< Действие для создания прямоугольника по центру и п-в углу.
  QAction * m_actionRectangleByVertices{nullptr};      ///< Действие для создания прямоугольника по двум углам диагонали.
  std::unique_ptr<controller::ZoomTool> m_zoomTool;    ///< Инструмент для изменения масштаба
  std::optional<QString> m_currentFilePath;            ///< Текущий путь к файлу
  model::Color m_currentColor;
  int m_currentWidth = properties::c_defaultWidth;

  /// Проверка наличия команд и установка состояния кнопок
  void CheckActions();

public:
  /// Конструктор.
  LineCrafters(QWidget * parent = nullptr);
  /// Событие перерисовки окна
  virtual void paintEvent(QPaintEvent * event) override;
    /// Выход из приложения
  void closeEvent(QCloseEvent *event) override;
  /// Событие обработки нажатия мыши
  void MousePressEvent(const UserMouseAction &);
  /// Событие обработки движения мыши
  void MouseMoveEvent(const UserMouseAction &);
  /// Событие обработки отпускания мыши
  void MouseReleaseEvent(const UserMouseAction &);
  /// Обработка прокрутки колеса мыши
  void MouseWheelEvent(const UserWheelAction &);
  auto GetEditor() { return m_editor; }
  /// Вспомогательный метод, выводящий предупреждение о потере данных, если есть незафиксированные изменения
  bool SavingUserData();

private slots:
  /// Обработчик сигнала создания нового документа.
  void CreateNewDocument();
  /// Создание инструмента для создания точки.
  void CreateDot();
  /// Создание инструмента для создания отрезка.
  void CreateLine();
  /// Создание инструмента для создания прямоугольника.
  void CreateRectangle();
  /// Создание инструмента для создания ломаной.
  void CreateBrokenLine();
  /// Изменение толщины фигур слайдером.
  void WidthSliderChanged();
  /// Изменение цвета фигур.
  void ColorChanged();
  /// Сохранения документа
  void SaveDocument();
  /// Чтение графического документа
  void OpenDocument();
  /// Отмена последнего действия
  void Undo();
  /// Перевыполнение последнего отмененного действия
  void Redo();
  // Обработка кнопки инструмента
  void ProcessToolButton(QAbstractButton * button, controller::ToolType type);
  /// Удаление выбранных фигур
  void DeleteSelectedFigures();
  /// Увеличить масштаб
  void ZoomOut();
  /// Уменьшить масштаб
  void ZoomIn();
  /// Сбросить масштаб
  void ZoomReset();
  /// Вызывается при нажатии кнопки
  void ClickButton(QAbstractButton *);
  /// Обработка кнопки прямоугольника
  void PressRectangleButton();
  /// Переместить группу выбранных фигур
  void SelectMoveTool();
  /// Изменение толщины фигур через строку.
  void WidthSpinBoxChanged();
};
