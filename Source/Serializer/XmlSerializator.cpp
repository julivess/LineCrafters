#include "XmlSerializator.h"

#include <QFile>
#include <QSaveFile>

#include "UtilitiesXml.h"
#include "XmlSerializatorVisitor.h"

//------------------------------------------------------------------------------
/**
Прочитать список фигур из файла
\param path Путь к файлу
\param picture Класс, содержащий данные о фигурах на экране
\return индекатор об спешном чтении
*/
//---
bool XmlSerializator::Read(const std::string & path, model::Picture & picture) const
{
  QString file_path = QString::fromUtf8(path);

  QFile file(file_path);
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
  {
    assert(false && "error open file");
    return false;
  }

  QXmlStreamReader xml(&file);

  DeserializerFiguresScene(xml, picture);

  return true;
}

//------------------------------------------------------------------------------
/**
Записать фигуры из Picture в файл
\param path Путь к файлу
\param picture Класс, содержащий данные о фигурах на экране
\return индекатор об спешной записи в файл
*/
//---
bool XmlSerializator::Write(const std::string & path, const model::Picture & picture) const
{
  QFile file(QString::fromUtf8(path));
  if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
  {
    assert(false && "Falied to open file");
    return false;
  }

  QXmlStreamWriter xml(&file);
  xml.setAutoFormatting(true);

  SerializeFiguresScene(xml, picture);

  return true;
}

//------------------------------------------------------------------------------
/**
Сериализация объекта фигуры в XML-представлении
определяет тип фигуры и выполняет преобразование в xml объект
\param figure указатель на фигуру
\return xml выходной поток 
*/
//---
void XmlSerializator::SerializeFigure(QXmlStreamWriter & xml, const std::shared_ptr<model::IFigure> figure) const
{
  if (!figure)
    return;
  XmlSerializatorVisitor visitor(xml);
  figure->Accept(visitor);
}

//------------------------------------------------------------------------------
/**
Сериализация сцены с фигами в XML-представлении
итерируется по контейнеру с фигурами и для каждого элемента произдобит сериализацию 
\param picture классБ содержащий данные о фигурах на экране
\param xml выходной поток 
*/
//---
void XmlSerializator::SerializeFiguresScene(QXmlStreamWriter & xml, const model::Picture & picture) const
{
  xml.writeStartDocument();
  xml.writeStartElement(serializer::c_root);

  for (const auto & figure : picture.GetFigures())
  {
    if (!figure)
    {
      assert(false && "skipping null figure");
      continue;
    }
    SerializeFigure(xml, figure);
  }

  xml.writeEndElement();
  xml.writeEndDocument();
}

//------------------------------------------------------------------------------
/**
Дессериализация объекта фигуры из XML-представления
\param xml входной поток, содержащий xml-представление фигуры
\return фигура, полученная из обьекта
*/
//---
std::shared_ptr<model::IFigure> XmlSerializator::DeserializeFigure(QXmlStreamReader & xml) const
{
  if (!xml.attributes().hasAttribute(serializer::c_typeFigure))
  {
    assert(false && "Missing 'type' attribute in Figure element");
    return nullptr;
  }
  const QString type_str = xml.attributes().value(serializer::c_typeFigure).toString();
  if (auto type = serializer::StringToType(type_str))
  {
    switch (type.value())
    {
      case model::FigureType::Dot:
        return DotFromXml(xml);
      case model::FigureType::Line:
        return LineFromXml(xml);
      case model::FigureType::Rectangle:
        return RectangleFromXml(xml);
      case model::FigureType::BrokenLine:
        return BrokenLineFromXml(xml);
    }
  }
  return nullptr;
}

//------------------------------------------------------------------------------
/**
Дессериализация сцены с фигурами из XML-представления, записывая из в Picture
\param xml входной поток, содержащий xml-представление фигуры
\param picture класс, хранящий информацию о фигурах. 
*/
//---
void XmlSerializator::DeserializerFiguresScene(QXmlStreamReader & xml, model::Picture & picture) const
{
  while (xml.readNextStartElement())
  {
    if (xml.name().toUtf8() == serializer::c_figure)
    {
      auto figure = DeserializeFigure(xml);
      if (figure)
      {
        picture.AddFigure(figure);
      }
      else
      {
        xml.skipCurrentElement();
      }
    }
  }
}
