#pragma once

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>

#include "../Model/Picture.h"
#include "ISerializer.h"

////////////////////////////////////////////////////////////////////////////////
//
/// Класс сериализатора в формат Json
/**
   Реализует интерфейс ISerializator, осуществляет сериализацию данных в формат json,
	 а так же осуществляет десериализацию данных из json формата. 
*/
////////////////////////////////////////////////////////////////////////////////
class JsonSerializator : public ISerializer
{
public:
  /// Чтение данных из json-файла
  virtual bool Read(const std::string & path, model::Picture & picture) const override;
  /// Запись данных в json-файл
  virtual bool Write(const std::string & path, const model::Picture & picture) const override;

private:
  /// Вспомогательный метод для загрузки json объектов из файла
  bool LoadFromFile(QJsonDocument & doc, const QString & file_path) const;
  /// Вспомогательный метод для сохранение json обьектов в файл
  bool SaveToFile(const QJsonDocument & doc, const QString & file_path) const;

  /// Вспогательный метод, осуществляющий сериализацию фигуры
  QJsonObject SerializerFigure(const std::shared_ptr<model::IFigure> figure) const;
  /// Вспомогательный метод, дессеривлизующий фигуру
  std::shared_ptr<model::IFigure> DeserializeFigure(const QJsonObject & obj) const;
};
