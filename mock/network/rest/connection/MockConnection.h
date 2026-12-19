#pragma once

#include <gmock/gmock.h>

#include "network/rest/connection/IConnection.h"

namespace HomeCompa::RestAPI::Test {

class MockConnectionObserver : public IConnection::IObserver
{
public: // IConnection::IObserver
	MOCK_METHOD(void, HandleReceivedData, (const QJsonValue& data), (override));
};

class MockConnection : public IConnection
{
public: // IConnection
	MOCK_METHOD(void, Get, (const std::string& request), (override));
	MOCK_METHOD(const std::string&, Url, (), (const, noexcept, override));
	MOCK_METHOD(const Headers&, GetHeaders, (), (const, override));
	MOCK_METHOD(void, Register, (IObserver * observer), (override));
	MOCK_METHOD(void, Unregister, (IObserver * observer), (override));
};

static_assert(!std::is_abstract_v<MockConnectionObserver>, "MockConnectionObserver is abstract!");
static_assert(!std::is_abstract_v<MockConnection>, "MockConnection is abstract!");

}
