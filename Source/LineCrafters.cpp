#include "LineCrafters.h"

#include <QActionGroup>
#include <QColorDialog>
#include <QMessageBox>

#include "Controller/CreateDotTool.h"
#include "Controller/CreateLineTool.h"
#include "Controller/ToolFactory.h"
#include "DefaultProperties.h"
#include "Serializer/JsonSerializator.h"
#include "Serializer/SerializerFactory.h"
#include "Serializer/XmlSerializator.h"
#include "View/CommandDescriptions.h"
#include "View/MouseButtonUtils.h"


//-----------------------------------------------------------------------------
/**
  Проверка наличия команд и установка состояния кнопок.
*/
//---
void LineCrafters::CheckActions()
{
  ui.UndoAction->setEnabled(!m_editor->IsEmptyDoneCommands());
  ui.RedoAction->setEnabled(!m_editor->IsEmptyCancelCommands());
  ui.actionDelete->setEnabled(!m_editor->IsEmptySelectedFigures());
  ui.actionIncrease->setEnabled(!m_editor->IsMaximumScale());
  ui.actionDecrease->setEnabled(!m_editor->IsMinimumScale());
  ui.actionResetScale->setEnabled(!m_editor->IsDefaultScale());
}


//-----------------------------------------------------------------------------
/**
  Инициализирует пользовательский интерфейс, настраивает внешний вид элементов
  и подключает сигналы.
  Конструктор заменяет существующий виджет на новый экземпляр класса PaintArea,
  который будет использоваться в качестве области для рисования и передает PaintArea
  в editor.
  \param parent Родительский виджет, по умолчанию nullptr.
*/
//---
LineCrafters::LineCrafters(QWidget * parent)
  : QMainWindow(parent)
  , m_pressedButton{nullptr}
{
  m_editor = std::make_shared<controller::Editor>(std::make_shared<model::Picture>());

  ui.setupUi(this);
  ui.WidthSlider->setStyleSheet("QSlider::handle:horizontal {"
                                "   background: dark gray;" // Цвет ползунка
                                "   width: 20px;"           // Ширина
                                "   height: 20px;"          // Высота
                                "   margin: -10px 0;"       // Выравнивание по дорожке
                                "   border-radius: 10px;"   // Закругление
                                "}");

  QLayout * parentLayout = ui.widget->parentWidget()->layout();
  m_paintArea = std::make_shared<view::PaintArea>(*this, ui.widget->parentWidget());
  parentLayout->replaceWidget(ui.widget, m_paintArea.get());
  ui.widget->deleteLater();
  ui.widget = m_paintArea.get();
  m_editor->AddObserver(m_paintArea);

  auto factory = controller::ToolFactory(m_editor);
  m_editor->AddTool(factory.createTool(controller::ToolType::ZoomTool));
  m_zoomTool = std::make_unique<controller::ZoomTool>(m_editor);

  // Настройка группы кнопок
  m_figureButtons.addButton(ui.DotButton);
  connect(ui.DotButton, &QPushButton::toggled, this, &LineCrafters::CreateDot);
  m_figureButtons.addButton(ui.LineSegmentButton);
  connect(ui.LineSegmentButton, &QPushButton::toggled, this, &LineCrafters::CreateLine);
  m_figureButtons.addButton(ui.BrokenLineButton);
  connect(ui.BrokenLineButton, &QPushButton::toggled, this, &LineCrafters::CreateBrokenLine);
  m_figureButtons.addButton(ui.MoveButton);
  connect(ui.MoveButton, &QPushButton::toggled, this, &LineCrafters::SelectMoveTool);

  connect(ui.newDocumentAction, &QAction::triggered, this, &LineCrafters::CreateNewDocument);
  connect(ui.actionOpenDocument, &QAction::triggered, this, &LineCrafters::OpenDocument);
  connect(ui.actionSaveDocument, &QAction::triggered, this, &LineCrafters::SaveDocument);

  connect(&m_figureButtons, &QButtonGroup::buttonClicked, this, &LineCrafters::ClickButton);

  // Настройка кнопки создания прямоугольника
  ui.RectangleButton->setCheckable(true);
  m_figureButtons.addButton(ui.RectangleButton);

  QMenu * menuRectangleButton = new QMenu(ui.RectangleButton);
  QActionGroup * methodGroup = new QActionGroup(this);

  m_actionRectangleByCenterRightUp =
    menuRectangleButton->addAction(CommandDescriptions::c_rectangleByCenterRightUp, this, &LineCrafters::CreateRectangle);
  m_actionRectangleByVertices =
    menuRectangleButton->addAction(CommandDescriptions::c_rectangleByVerticesTool, this, &LineCrafters::CreateRectangle);

  m_actionRectangleByCenterRightUp->setCheckable(true);
  m_actionRectangleByVertices->setCheckable(true);
  methodGroup->addAction(m_actionRectangleByCenterRightUp);
  methodGroup->addAction(m_actionRectangleByVertices);
  m_actionRectangleByCenterRightUp->setChecked(true);

  ui.RectangleButton->setMenu(menuRectangleButton);
  ui.RectangleButton->setPopupMode(QToolButton::MenuButtonPopup);
  ui.RectangleButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
  connect(ui.RectangleButton, &QToolButton::toggled, this, &LineCrafters::CreateRectangle);
  connect(menuRectangleButton, &QMenu::triggered, this, &LineCrafters::PressRectangleButton);

  // Подключаем сигнал изменения слайдера толщины и изменения цвета
  connect(ui.WidthSlider, &QSlider::valueChanged, this, &LineCrafters::WidthSliderChanged);
  connect(ui.WidthSpinBox, &QSpinBox::valueChanged, this, &LineCrafters::WidthSpinBoxChanged);
  ui.WidthSlider->setMaximum(properties::c_maximumWidth);
  ui.WidthSpinBox->setMaximum(properties::c_maximumWidth);
  connect(ui.PickColorButton, &QPushButton::clicked, this, &LineCrafters::ColorChanged);

  // Подключение сигналов отмены и перевыполнения команд
  connect(ui.UndoAction, &QAction::triggered, this, &LineCrafters::Undo);
  connect(ui.RedoAction, &QAction::triggered, this, &LineCrafters::Redo);

  // Подключам сигнал о масштабировании
  connect(ui.actionIncrease, &QAction::triggered, this, &LineCrafters::ZoomIn);
  connect(ui.actionDecrease, &QAction::triggered, this, &LineCrafters::ZoomOut);
  connect(ui.actionResetScale, &QAction::triggered, this, &LineCrafters::ZoomReset);

  // Удаление выбранных фигур
  connect(ui.actionDelete, &QAction::triggered, this, &LineCrafters::DeleteSelectedFigures);

  m_currentWidth = ui.WidthSpinBox->value();
}

//-----------------------------------------------------------------------------
/**
  Событие перерисовки окна.
  \param event Событие перерисовки.
*/
//---
void LineCrafters::paintEvent(QPaintEvent * event)
{
  QMainWindow::paintEvent(event);
  CheckActions();
}

//-----------------------------------------------------------------------------
/**
  Событие обработки нажатия мыши.
  Если курсор находится в области виджета рисования, то преобразуем координаты нажатия в
  локальные для виджета рисования и передаем в инструмент. Происходит обработка привязки курсора.
  \param event Событие мыши.
*/
//---
void LineCrafters::MousePressEvent(const UserMouseAction & action)
{
  for (auto it = m_editor->GetActiveTools().rbegin(); it != m_editor->GetActiveTools().rend(); ++it)
  {
    if ((*it)->MousePressEvent(action))
      break;
  }
}


//-----------------------------------------------------------------------------
/**
  Обработка события прокрутки колесика мыши
  \param action Параметр содержащий информацию о событии мыши.
 */
//---
void LineCrafters::MouseWheelEvent(const UserWheelAction & action)
{
  bool trigger = false;
  for (auto it = m_editor->GetActiveTools().rbegin(); it != m_editor->GetActiveTools().rend(); ++it)
  {
    if ((*it)->WheelEvent(action))
    {
      trigger |= (*it)->WheelEvent(action);
      m_paintArea->update();
      break;
    }
  }
}


//-----------------------------------------------------------------------------
/**
  Выход из приложения
  \param event Событие перерисовки.
*/
//---
void LineCrafters::closeEvent(QCloseEvent* event)
{
  if (SavingUserData()) {
    return;
  }
  event->accept();
}


//-----------------------------------------------------------------------------
/**
  При наличии несохраненных изменений выводит предупрежедние о потере
  пользовательских данных с возможность их сохранить
 */
//---
bool LineCrafters::SavingUserData()
{
  if (!m_editor->IsDocumentModified())
    return false;
  auto reply = QMessageBox::question(this, "Несохраненные изменения", "Документ содержит несохраненные изменения. Сохранить?",
                                     QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
  if (reply == QMessageBox::Cancel)
    return true;
  if (reply == QMessageBox::Discard)
    return false;
  SaveDocument();
  return m_editor->IsDocumentModified();
}


//-----------------------------------------------------------------------------
/**
  Событие обработки отпускания кнопки мыши.
  Событие передается по инструментам, пока один из них не выполнит его.
  \param action Параметр содержащий информацию о событии мыши.
*/
//---
void LineCrafters::MouseReleaseEvent(const UserMouseAction & action)
{
  for (auto it = m_editor->GetActiveTools().rbegin(); it != m_editor->GetActiveTools().rend(); ++it)
  {
    if ((*it)->MouseReleaseEvent(action))
      break;
  }
}


//-----------------------------------------------------------------------------
/**
  Событие обработки движения кнопки мыши.
  Событие передается по инструментам, пока один из них не выполнит его.
  \param action Параметр содержащий информацию о событии мыши.
*/
//---
void LineCrafters::MouseMoveEvent(const UserMouseAction & action)
{
  for (auto it = m_editor->GetActiveTools().rbegin(); it != m_editor->GetActiveTools().rend(); ++it)
  {
    if ((*it)->MouseMoveEvent(action))
      break;
  }
}


//-----------------------------------------------------------------------------
/**
  Создается новый контроллер с новой моделью.
  Обновляем PaintArea, передавая ему пустой вектор фигур.
*/
//---
void LineCrafters::CreateNewDocument()
{
  if (SavingUserData())
    return;
  std::shared_ptr<model::Picture> newPicture = std::make_shared<model::Picture>();
  m_editor = std::make_shared<controller::Editor>(newPicture);
  m_editor->AddObserver(m_paintArea);
  m_paintArea->Update(newPicture->GetFigures());

  AppearanceOptions currentAppearance;
  currentAppearance.m_color = m_currentColor;
  currentAppearance.m_thickness = m_currentWidth;
  m_editor->SetCurrentAppearanceOptions(currentAppearance);

  m_currentFilePath = std::nullopt;

  auto factory = controller::ToolFactory(m_editor);
  m_editor->AddTool(factory.createTool(controller::ToolType::ZoomTool));
  m_zoomTool = std::make_unique<controller::ZoomTool>(m_editor);

  if (auto checkedButton = m_figureButtons.checkedButton())
  {
    m_figureButtons.setExclusive(false);
    checkedButton->setChecked(false);
    m_figureButtons.setExclusive(true);
  }
  m_pressedButton = nullptr;
}


//-----------------------------------------------------------------------------
/**
  Создание инструмента для создания точки.
*/
//---
void LineCrafters::CreateDot()
{
  ProcessToolButton(ui.DotButton, controller::ToolType::DotTool);
}


//-----------------------------------------------------------------------------
/**
  Создание инструмента для создания отрезка.
*/
//---
void LineCrafters::CreateLine()
{
  ProcessToolButton(ui.LineSegmentButton, controller::ToolType::LineTool);
}


//-----------------------------------------------------------------------------
/**
  Создание инструмента для создания прямоугольника по двум вершинам или по центру и правой-верхней вершине.
  Удаление предыдущих созданных инструментов создания прямоугольника.
  Проверка на нажатие нужной кнопки и добавление инструмента.
*/
//---
void LineCrafters::CreateRectangle()
{
  auto factory = controller::ToolFactory(m_editor);
  m_editor->DeleteTool(controller::ToolType::RectangleByVerticesTool);
  m_editor->DeleteTool(controller::ToolType::RectangleByCenterRightUpTool);
  if (ui.RectangleButton->isChecked())
  {
    auto toolType = m_actionRectangleByVertices->isChecked() ? controller::ToolType::RectangleByVerticesTool
                                                             : controller::ToolType::RectangleByCenterRightUpTool;
    m_editor->AddTool(factory.createTool(toolType));
  }
}


//-----------------------------------------------------------------------------
/**
  Создание инструмента для создания ломаной.
*/
//---
void LineCrafters::CreateBrokenLine()
{
  ProcessToolButton(ui.BrokenLineButton, controller::ToolType::BrokenLineTool);
}


//-----------------------------------------------------------------------------
/**
  Сохранение графического документа
*/
//---
void LineCrafters::SaveDocument()
{
  if (!m_currentFilePath)
  {
    QString filter = "XML Files (*.xml);;JSON Files (*.json)";
    QString selected_filter;
    QString qpath = QFileDialog::getSaveFileName(this, "Save file", QDir::homePath(), filter, &selected_filter);
    if (qpath.isEmpty())
      return;
    m_currentFilePath = qpath;
  }

  QFileInfo file_info(m_currentFilePath.value());
  QString ext = file_info.suffix().toLower();

  const auto & factories = SerializerFactory::registry();
  const auto & it = factories.find(ext);
  if (it != factories.end())
  {
    if (m_editor->SaveDocument(*(it->second->Create()), m_currentFilePath.value().toUtf8().constData()))
    {
      m_editor->MarkAsSave();
    }
  }
  else
  {
    QMessageBox::warning(this, "Ошибка", "Неподдерживаемый формат!");
  }
}


//-----------------------------------------------------------------------------
/**
  Открыть графический документ
*/
//---
void LineCrafters::OpenDocument()
{
  QString filter = "Все поддерживаемые файлы (*.json *.xml);;XML Files (*.xml);;JSON Files (*.json)";
  QString qpath = QFileDialog::getOpenFileName(this, "Open File", QDir::homePath(), filter);
  if (qpath.isEmpty())
    return;

  QFileInfo file_info(qpath);
  QString ext = file_info.suffix().toLower();

  const auto & factories = SerializerFactory::registry();
  const auto & it = factories.find(ext);
  if (it != factories.end())
  {
    CreateNewDocument();
    m_currentFilePath = qpath;
    m_editor->OpenDocument(*(it->second->Create()), qpath.toUtf8().constData());
    m_editor->MarkAsSave();
  }
  else
  {
    QMessageBox::warning(this, "Ошибка", "Неподдерживаемый формат файла!");
  }
  CheckActions();
}


//-----------------------------------------------------------------------------
/**
  Отмена последнего действия.
*/
//---
void LineCrafters::Undo()
{
  m_editor->UndoCommand();
}


//-----------------------------------------------------------------------------
/**
  Повтор последнего отмененного действия.
*/
//---
void LineCrafters::Redo()
{
  m_editor->RedoCommand();
}


//-----------------------------------------------------------------------------
/**
  Уменьшить масштаб на 10%
*/
//---
void LineCrafters::ZoomOut()
{
  m_zoomTool->ZoomOut(rect().center());
  m_paintArea->update();
}


//-----------------------------------------------------------------------------
/**
  Увеличить масштаб на 10%
*/
//---
void LineCrafters::ZoomIn()
{
  m_zoomTool->ZoomIn(rect().center());
  m_paintArea->update();
}


//-----------------------------------------------------------------------------
/**
  Сбросить масштаб 
*/
//---
void LineCrafters::ZoomReset()
{
  m_zoomTool->ZoomReset();
  m_paintArea->update();
}


//-----------------------------------------------------------------------------
/**
  Изменение ширины фигур через слайдер. Значения на слайдере корректируются.
*/
//---
void LineCrafters::WidthSliderChanged()
{
  m_currentWidth = ui.WidthSlider->value();
  ui.WidthSpinBox->setValue(m_currentWidth);
  AppearanceOptions currentAppearance(m_editor->GetCurrentAppearanceOptions());
  currentAppearance.m_thickness = m_currentWidth;
  m_editor->SetCurrentAppearanceOptions(currentAppearance);
}


//-----------------------------------------------------------------------------
/**
  Изменение цвета фигур.
*/
//---
void LineCrafters::ColorChanged()
{
  auto qtColor = QColorDialog::getColor();
  m_currentColor = model::Color(qtColor.red(), qtColor.green(), qtColor.blue(), qtColor.alpha());
  AppearanceOptions currentAppearance(m_currentColor, m_editor->GetCurrentAppearanceOptions().m_thickness);
  m_editor->SetCurrentAppearanceOptions(currentAppearance);
}


//-----------------------------------------------------------------------------
/**
  Если кнопка, переданная в качестве аргумента, находится в состоянии нажата,
  добавляется заданный тип инструмента. Иначе – удаляется инструмент данного типа.
  \param button Кнопка инструмента
  \param type Тип инструмента
*/
//---
void LineCrafters::ProcessToolButton(QAbstractButton * button, controller::ToolType type)
{
  auto factory = controller::ToolFactory(m_editor);
  if (button->isChecked())
  {
    m_editor->AddTool(factory.createTool(type));
  }
  else
  {
    m_editor->DeleteTool(type);
  }
}


//-----------------------------------------------------------------------------
/**
  Удаление группы выделенных фигур.
*/
//---
void LineCrafters::DeleteSelectedFigures()
{
  m_editor->DeleteSelectedFigures();
}


//-----------------------------------------------------------------------------
/**
  Проверка на "нажатость" кнопки.
  \param button Нажатая кнопка.
*/
//---
void LineCrafters::ClickButton(QAbstractButton * button)
{
  if (m_pressedButton == button)
  {
    m_figureButtons.setExclusive(false);
    button->setChecked(false);
    m_figureButtons.setExclusive(true);
    m_pressedButton = nullptr;
  }
  else
    m_pressedButton = button;
}


//-----------------------------------------------------------------------------
/**
  Отжатие предыдущей кнопки и нажатие кнопки создания прямоугольника.
*/
//---
void LineCrafters::PressRectangleButton()
{
  m_figureButtons.setExclusive(false);
  if (auto button = m_figureButtons.checkedButton())
    button->setChecked(false);
  ui.RectangleButton->setChecked(true);
  m_pressedButton = ui.RectangleButton;
  m_figureButtons.setExclusive(true);
}


//-----------------------------------------------------------------------------
/**
  Перемещение группы выделенных фигур
*/
//---
void LineCrafters::SelectMoveTool()
{
  ProcessToolButton(ui.MoveButton, controller::ToolType::MoveTool);
}

//-----------------------------------------------------------------------------
/**
  Изменение толщины фигур через строку. Значения на слайдере корректируются.
*/
//---
void LineCrafters::WidthSpinBoxChanged()
{
  int m_currentWidth = ui.WidthSpinBox->value();
  ui.WidthSlider->setValue(m_currentWidth);
  AppearanceOptions currentAppearance(m_editor->GetCurrentAppearanceOptions());
  currentAppearance.m_thickness = m_currentWidth;
  m_editor->SetCurrentAppearanceOptions(currentAppearance);
}
