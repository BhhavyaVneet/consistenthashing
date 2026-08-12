#include <algorithm>
#include <cstdint>
#include <sstream>
#include <vector>
#include <map>
#include <unordered_map>
#include <numeric>
#include <string>
#include <iostream>
// TODO (why-ch): implement per the lesson description.

using namespace std;

uint64_t hsum(const string &s)
{
    uint64_t hash = std::accumulate(s.begin(), s.end(), uint64_t{0}, [](uint64_t sum, char c)
                                    { return sum + static_cast<unsigned char>(c); });
    return hash;
}

void createworkingset(const std::vector<string> &keys, std::map<string, uint64_t> &wtohash)
{
    for (const auto &key : keys)
    {
        wtohash[key] = hsum(key);
    }
}

int main()
{
    string line;
    std::map<std::string, uint64_t> stohash;
    std::unordered_map<std::string, size_t> lastbefore;
    while (getline(cin, line))
    {
        if (line.empty())
            continue;
        std::istringstream iss(line);
        std::vector<string> tokens;
        std::string word;
        while (iss >> word)
        {
            tokens.push_back(word);
        }
        if (tokens.empty())
            continue;

        if (tokens[0] == "KEYS")
        {
            tokens.erase(tokens.begin());
            std::sort(tokens.begin(), tokens.end());
            createworkingset(tokens, stohash);
        }
        else
        {
            if (tokens.size() < 2)
                continue;
            int moved = 0;
            size_t nodes = std::stoul(tokens[1]);
            if (nodes == 0)
                continue;
            for (const auto &[key, val] : stohash)
            {
                size_t temp = val % nodes;
                if (tokens[0] == "AFTER")
                {
                    auto it = lastbefore.find(key);
                    if (it != lastbefore.end() && it->second != temp)
                        moved += 1;
                }
                else if (tokens[0] == "BEFORE")
                {
                    lastbefore[key] = temp;
                }
                cout << key << ": " << temp << "\n";
            }
            if (tokens[0] == "AFTER")
            {
                cout << "moved=" << moved << "\n";
            }
        }
    }
}
