#include "day"

//---------------------------------------------------------------------------//
namespace aoc::YEAR::DAY {

//---------------------------------------------------------------------------//
// Test data
std::string testinput (
R"(Seed: abcde
Password start: 60
Password length: 8)");

//---------------------------------------------------------------------------//
inline std::istream& test_input() {
    static std::stringstream ss;
    return ss = std::stringstream ( testinput );;
}

//---------------------------------------------------------------------------//
int64_t calc ( int64_t v, int64_t seed_len ) {
    int64_t i = 1;
    v -= seed_len;
    while ( v > i - 1 ) {
        v -= i++;
    }
    return 2 * ( i - 1 ) - v;
}

//---------------------------------------------------------------------------//
auto& skip ( std::stringstream& s, int c=1 ) {
    std::string t;
    while ( c-- )
        s >> t;
    return s;
}

//---------------------------------------------------------------------------//
auto load( std::istream& file ) {
    std::string line, seed;
    std::stringstream ss;
    int64_t start, len;

    getline (file, line, '\n');
    ss.clear(); ss.str ( line );
    skip(ss) >> seed;

    getline (file, line, '\n');
    ss.clear(); ss.str ( line );
    skip(ss,2) >> start;

    getline (file, line, '\n');
    ss.clear(); ss.str ( line );
    skip(ss,2) >> len;

    return std::make_tuple ( seed, start, len );
}

//---------------------------------------------------------------------------//
void Task_1 ( ::std::istream& puzzle_input ) {
    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;
    auto [seed,start,len] = load ( file );

    start--; // index couting from 0

    std::string str = seed;
    for ( int i=0; str.size() <= start+len; i++ ) {
        for ( int j=0;j<i+1;j++ ) {
            str.push_back( str[2*i-j] );
        }
    }

    OUT ( str.substr ( start, len ) );
}

//---------------------------------------------------------------------------//
void Task_2 ( ::std::istream& puzzle_input ) {
    auto ans = std::string{};
    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;

    auto [seed, start, len] = load ( file );
    //std:println("{} {} {}", seed, start, len );
    start--; // index couting from 0

    start += 100'000'000'000'000;

    for ( int64_t i=start; i<start+len; i++ ) {
        int64_t ii=i;
        do {
        ii = calc ( ii, seed.size() );
        } while ( ii >= seed.size() );
        ans += seed[ii];
    }

    OUT ( ans );
}

//---------------------------------------------------------------------------//

}
//---------------------------------------------------------------------------//
