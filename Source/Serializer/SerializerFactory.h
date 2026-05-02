#pragma once
#include "ISerializer.h"
#include "XmlSerializator.h"
#include "JsonSerializator.h"
#include <memory>
#include <map>
#include <QString>

class XmlSerializerFactory;
class JsonSerializerFactory;

////////////////////////////////////////////////////////////////////////////////
//
/// Абстрактная фабрика сериализаторов
/**
  Определяет статический метод регистрации возможных серализаторов
*/
////////////////////////////////////////////////////////////////////////////////
class SerializerFactory {
public:
	virtual ~SerializerFactory() = default;
	/// Создает экземпляр конкретного сериализатора 
	virtual std::unique_ptr<ISerializer> Create() const = 0;
	/// Вернет статический словать зарегестрированных фабрик
	static const std::map<QString, std::unique_ptr<SerializerFactory>>& registry() {
		static std::map<QString, std::unique_ptr<SerializerFactory>> factories; 
		if (factories.empty()) {
			factories.emplace("xml", std::make_unique<XmlSerializerFactory>());
		  factories.emplace("json", std::make_unique<JsonSerializerFactory>());
		}
		return factories;
	}
};

////////////////////////////////////////////////////////////////////////////////
//
/// Фабрика для создания сериализатора Xml
/**
  Переопределяет метод Create(), возвращая указательна XmlSerializer
*/
////////////////////////////////////////////////////////////////////////////////
class XmlSerializerFactory : public SerializerFactory {
public:
	std::unique_ptr<ISerializer> Create() const override {
		return std::make_unique<XmlSerializator>();
	}
};

////////////////////////////////////////////////////////////////////////////////
//
/// Фабрика для создания сериализатора Json
/**
  Переопределяет метод Create(), возвращая указательна JsonSerializer
*/
////////////////////////////////////////////////////////////////////////////////
class JsonSerializerFactory : public SerializerFactory {
	std::unique_ptr<ISerializer> Create() const override {
		return std::make_unique<JsonSerializator>();
	}
};