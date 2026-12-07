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
          utf8_(from_u8string(u8"z\u6c34\U0001d10b"))
    {}
    bool validate() const
    {
        std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> utf16conv;
#if (U_ICU_VERSION_MAJOR_NUM >= 76)
        mapnik::value_unicode_string ustr{utf16conv.from_bytes(utf8_)};
#else
        std::u16string utf16 = utf16conv.from_bytes(utf8_);
        mapnik::value_unicode_string ustr{utf16.data(), static_cast<int32_t>(utf16.size())};
#endif
        // 0x7a 0x6c34 0xd834 0xdd0b
        if (ustr.length() != 4)
            return false;
        if (ustr[0] != 0x7a && ustr[1] != 0x6c34 && ustr[2] != 0xd834 && ustr[3] != 0xdd0b)
            return false;
        return true;
    }
    bool operator()() const
    {
        mapnik::value_unicode_string ustr;
        std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> utf16conv;
        for (std::size_t i = 0; i < iterations_; ++i)
        {
#if (U_ICU_VERSION_MAJOR_NUM >= 76)
            ustr = utf16conv.from_bytes(utf8_);
#else
            std::u16string utf16 = utf16conv.from_bytes(utf8_);
            ustr = mapnik::value_unicode_string{utf16.data(), static_cast<int32_t>(utf16.size())};
#endif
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
          utf8_(from_u8string(u8"z\u6c34\U0001d10b"))
    {}
    bool validate() const
    {
        mapnik::transcoder tr_("utf-8");
        mapnik::value_unicode_string ustr = tr_.transcode(utf8_.data(), utf8_.size());
        // 0x7a 0x6c34 0xd834 0xdd0b
        if (ustr.length() != 4)
            return false;
        if (ustr[0] != 0x7a && ustr[1] != 0x6c34 && ustr[2] != 0xd834 && ustr[3] != 0xdd0b)
            return false;
        return true;
    }
    bool operator()() const
    {
        mapnik::transcoder tr_("utf-8");
        mapnik::value_unicode_string ustr;
        for (std::size_t i = 0; i < iterations_; ++i)
        {
            ustr = tr_.transcode(utf8_.data(), utf8_.size());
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
