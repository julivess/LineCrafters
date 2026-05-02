#pragma once
#include <QXmlStreamReader>
#include <QXmlStreamWriter>

#include "../Model/Picture.h"
#include "ISerializer.h"

////////////////////////////////////////////////////////////////////////////////
//
/// Класс сериализатора в формат XML
/**
   Реализует интерфейс ISerializator, осуществляет сериализацию данных в формат XML,
	 а так же осуществляет десериализацию данных из XML формата. 
*/
////////////////////////////////////////////////////////////////////////////////
class XmlSerializator : public ISerializer
{
public:
  /// Чтение данных из файла XML
  virtual bool Read(const std::string & path, model::Picture & picture) const override;
  /// Запись данных в файл XML
  virtual bool Write(const std::string & path, const model::Picture & picture) const override;

private:
  /// Осуществление сериализации объектов
  void SerializeFigure(QXmlStreamWriter & xml, const std::shared_ptr<model::IFigure> figure) const;
  /// Сериализация сцены с фигурами
  void SerializeFiguresScene(QXmlStreamWriter & xml, const model::Picture & picture) const;
  /// Осуществление десериализации объектов
  std::shared_ptr<model::IFigure> DeserializeFigure(QXmlStreamReader & xml) const;
  /// Десериализация сцены с фигурами
  void DeserializerFiguresScene(QXmlStreamReader & xml, model::Picture & picture) const;
};
