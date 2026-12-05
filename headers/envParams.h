#pragma once
#include <map>
#include <string>

namespace env
{

class envParams
{
    public:
        envParams();
        std::string_view operator[]( std::string paramName ) const;
        const std::map< std::string, std::string >& params() const;
    private:
        std::map< std::string, std::string > m_params;
};

} //namespace env