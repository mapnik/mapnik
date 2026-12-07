#include "bench_framework.hpp"
#include <mapnik/unicode.hpp>
#include <mapnik/util/from_u8string.hpp>
#include <mapnik/value.hpp>
#include <codecvt>

using mapnik::util::from_u8string;

class test : public benchmark::test_case
{
    std::string utf8_;

  public:
    test(mapnik::parameters const& params)
        : test_case(params),
          utf8_(from_u8string(u8"שלום"))
    {}
    bool validate() const
    {
        std::wstring_convert<std::codecvt_utf8<char32_t>, char32_t> utf32conv;
        std::u32string utf32 = utf32conv.from_bytes(utf8_);
        if (utf32.size() != 4)
            return false;
        if (utf32[0] != 0x5e9 && utf32[1] != 0x5dc && utf32[2] != 0x5d5 && utf32[3] != 0x5dd)
            return false;
        return true;
    }
    bool operator()() const
    {
        std::u32string utf32;
        std::wstring_convert<std::codecvt_utf8<char32_t>, char32_t> utf32conv;
        for (std::size_t i = 0; i < iterations_; ++i)
        {
            utf32 = utf32conv.from_bytes(utf8_);
        }
        return true;
    }
};


class test2 : public benchmark::test_case
{
    std::string utf8_;

  public:
    test2(mapnik::parameters const& params)
        : test_case(params),
          utf8_(from_u8string(u8"שלום"))
    {}
    bool validate() const
    {
        mapnik::transcoder tr_("utf-8");
        mapnik::value_unicode_string utf32 = tr_.transcode(utf8_.data(), utf8_.size());
        if (utf32.length() != 4)
            return false;
        if (utf32[0] != 0x5e9 && utf32[1] != 0x5dc && utf32[2] != 0x5d5 && utf32[3] != 0x5dd)
            return false;
        return true;
    }
    bool operator()() const
    {
        mapnik::transcoder tr_("utf-8");
        mapnik::value_unicode_string utf32;
        for (std::size_t i = 0; i < iterations_; ++i)
        {
            utf32 = tr_.transcode(utf8_.data(), utf8_.size());
        }
        return true;
    }
};

int main(int argc, char** argv)
{
    mapnik::setup();
    mapnik::parameters params;
    benchmark::handle_args(argc, argv, params);
    int return_value = 0;

    test test_runner(params);
    return_value = return_value | run(test_runner, "utf encode std::codecvt");
    test2 test_runner2(params);
    return_value = return_value | run(test_runner2, "utf encode ICU");
    return return_value;
}
