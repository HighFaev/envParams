#include "envParams.h"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <format>

namespace env
{

envParams::envParams()
{
    static constexpr const char* envFileName = ".env";
    std::string buf;
    std::ifstream envFile { envFileName };

    if( !envFile.is_open() )
        throw std::runtime_error( "No .env file with params!" );

    while( std::getline( envFile, buf ) )
    {
        if( buf[0] == '#' )
            continue;

        std::size_t index = buf.find('=');
        
        if( index == std::string::npos )
            continue;

        m_params[ buf.substr(0, index) ] = buf.substr( index + 1, buf.size() );
    }
    envFile.close();
}

std::string_view envParams::operator[]( std::string paramName ) const
{
    if( m_params.contains( paramName ) )
        return m_params.at( paramName );
    throw std::runtime_error( std::format( "Parametr - {} is unknown!", paramName ) );
}

const std::map< std::string, std::string >& envParams::params() const
{
    return m_params;
}

} //namespace env