#include "envParams.h"
#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <utility>

class envParamsTest : public testing::Test
{
    public:
        envParamsTest() :
            m_beforeTestsPath( std::filesystem::current_path() ),
            m_envPath( std::filesystem::temp_directory_path() / "env" ),
            m_envFilePath( m_envPath / ".env" )
        {}
        constexpr static size_t paramsAmount = 5;
        constexpr static std::pair< std::string_view, std::string_view > requestValue[ paramsAmount ] = {
            { "PG_HOST", "localhost:port" },
            { "PG_DBNAME", "example_dbname" },
            { "PG_USER", "example_user" },
            { "PG_PASSWORD", "example_password" },
            { "PARAMETR_WITH_EQUAL", "ABC=ABC" }
        };
    protected:
        void SetUp() override
        {
            std::filesystem::create_directory( m_envPath );
            std::filesystem::current_path( m_envPath ); //< SetUp current path for envParams scan
            std::ofstream envFile{ m_envFilePath };
            envFile << _envFileContent;
        }
        void TearDown() override
        {
            std::filesystem::current_path( m_beforeTestsPath );
            std::filesystem::remove_all( m_envPath );
        }
    private:
        constexpr static const char* _envFileContent = "\n#COMMENT\n  \nPG_HOST=localhost:port\nPG_DBNAME=example_dbname\n#COMMENT\nPG_USER=example_user\nPG_PASSWORD=example_password\nPARAMETR_WITH_EQUAL=ABC=ABC\n#COMMENT";     
        std::filesystem::path m_envPath;
        std::filesystem::path m_envFilePath;
        std::filesystem::path m_beforeTestsPath;
};

TEST_F(envParamsTest, AllParamsScannedCorrectly_ReturnParamsAmount)
{
    env::envParams params;
    EXPECT_EQ( params.params().size(), envParamsTest::paramsAmount );
}

TEST_F(envParamsTest, ParamsStoresWithoutLoss_AllParamsEquals)
{
    env::envParams params;
    for( auto& param : envParamsTest::requestValue )
    {
        std::string request = param.first.data();
        std::string value = param.second.data();
        EXPECT_EQ( params[ request ], value );
    }
}

int main(int argc, char* argv[])
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}