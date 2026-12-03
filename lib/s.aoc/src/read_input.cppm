export module aoc:read_input;
import gs;

static string session_cookie_header() {
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable: 4996) // std::getenv is flagged as unsafe by MSVC
#endif
    char const* token = std::getenv("ADVENT_OF_CODE_SESSION");
#ifdef _MSC_VER
#pragma warning(pop)
#endif

    if (!token || *token == '\0')
        throw std::runtime_error("ADVENT_OF_CODE_SESSION is not set");

    return fmt("Cookie: session={}", token);
}

static void remove_trailing_newline(string& s) {
    if (s.ends_with('\n')) {
        s.remove_postfix(1);
        if (s.ends_with('\r'))
            s.remove_postfix(1);
    }
}

export string read_input(int year, int day) {
    string path = fmt("input_{}_day{:02}.txt", year, day);
    io::file f(path);
    if (f) {
        string s = io::read_text(f);
        remove_trailing_newline(s);
        return s;
    } else {
        auto options = http::request_options{session_cookie_header()};
        string s = io::read_text(http::get(fmt("https://adventofcode.com/{}/day/{}/input", year, day), options));
        remove_trailing_newline(s);
        io::write_text(path, s);
        return s;
    }
}
