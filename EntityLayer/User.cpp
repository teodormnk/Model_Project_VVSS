#include "User.h"

TestUser::TestUser(
    std::string firstName,
    std::string lastName,
    std::string email,
    std::string address,
    std::string phone,
    int id)
    // lista de initializari
    :
    m_firstName{ firstName },
    m_lastName { lastName  },
    m_email    { email     },
    m_address  { address   },
    m_phone    { phone     },
    m_id       { id        }
{
    if (m_firstName.empty())
        LoggerSingleton::getLoggerInstance()->log("Numele utilizatorului nu poate fi gol", Logger::Level::Error);
    if (m_lastName.empty())
        LoggerSingleton::getLoggerInstance()->log("Numele utilizatorului nu poate fi gol", Logger::Level::Error);
    if (m_email.empty() || m_email.find("@")==std::string::npos)
        LoggerSingleton::getLoggerInstance()->log("Email-ul utilizatorului este invalid", Logger::Level::Error);
    if (m_address.empty())
        LoggerSingleton::getLoggerInstance()->log("Adresa utilizatorului nu este completata", Logger::Level::Error);
    if (m_phone.size() != 10)
        LoggerSingleton::getLoggerInstance()->log("Telefonul utilizatorului este invalid", Logger::Level::Error);
}

TestUser::TestUser(const TestUser& other)
    :
    m_firstName{ other.m_firstName },
    m_lastName { other.m_lastName  },
    m_email    { other.m_email     },
    m_address  { other.m_address   },
    m_phone    { other.m_phone     },
    m_id       { other.m_id        }
{
}

TestUser::TestUser(TestUser&& other)
    :
    m_firstName { std::move(other.m_firstName) },
    m_lastName  { std::move(other.m_lastName ) },
    m_email     { std::move(other.m_email    ) },
    m_address   { std::move(other.m_address  ) },
    m_phone     { std::move(other.m_phone    ) },
    m_id        { std::move(other.m_id       ) }
{
}

TestUser& TestUser::operator=(const TestUser& other)
{
    if (this != &other) 
    {
        m_firstName = other.m_firstName;
        m_lastName  = other.m_lastName ;
        m_email     = other.m_email    ;
        m_address   = other.m_address  ;
        m_phone     = other.m_phone    ;
        m_id        = other.m_id       ;
    }
    return *this;
}

TestUser& TestUser::operator=(TestUser&& other)
{
    if (this != &other)
    {
        m_firstName = std::move(other.m_firstName) ;
        m_lastName  = std::move(other.m_lastName ) ;
        m_email     = std::move(other.m_email    ) ;
        m_address   = std::move(other.m_address  ) ;
        m_phone     = std::move(other.m_phone    ) ;
        m_id        = other.m_id                   ;

    }
    return *this;
}

int TestUser::getID() const
{
    return m_id;
}

std::string TestUser::getFirstName() const
{
    return m_firstName;
}

std::string TestUser::getLastName() const
{
    return m_lastName;
}

std::string TestUser::getEmail() const
{
    return m_email;
}

std::string TestUser::getAddress() const
{
    return m_address;
}

std::string TestUser::getPhone() const
{
    return m_phone;
}

void TestUser::setID(int id)
{
    m_id = id;
}

void TestUser::setFirstName(const std::string& firstName)
{
    if (firstName.empty())
        LoggerSingleton::getLoggerInstance()->log("Numele utilizatorului nu poate fi gol", Logger::Level::Error);
    else
        m_firstName = firstName;
}

void TestUser::setLastName(const std::string& lastName)
{
    if (lastName.empty())
        LoggerSingleton::getLoggerInstance()->log("Numele utilizatorului nu poate fi gol", Logger::Level::Error);
    else
        m_lastName = lastName;
}

void TestUser::setEmail(const std::string& email)
{
    if (email.empty() || email.find("@") == std::string::npos)
        LoggerSingleton::getLoggerInstance()->log("Email-ul utilizatorului este invalid", Logger::Level::Error);
    else
        m_email = email;
}

void TestUser::setAddress(const std::string& address)
{
    if (address.empty())
        LoggerSingleton::getLoggerInstance()->log("Adresa utilizatorului nu este completata", Logger::Level::Error);
    else
        m_address = address;
}

void TestUser::setPhone(const std::string& phone)
{
    if (phone.size() != 10)
        LoggerSingleton::getLoggerInstance()->log("Telefonul utilizatorului este invalid", Logger::Level::Error);
    else
        m_phone = phone;
}

void TestUser::printInformations() const
{
    std::println("User: {}, {}, {}, {}, {}, {}",
        m_firstName,
        m_lastName,
        m_email,
        m_address,
        m_phone,
        m_id);
}
