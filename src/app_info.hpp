#include <string>
#include <filesystem>

class Application
{
public:
    inline static const std::string_view EngineName = "Exordia";
    inline static std::string ProjectName{};

    inline static std::filesystem::path ProjectRoot{};
    inline static std::filesystem::path InternalDataPath{"./internal"};
};