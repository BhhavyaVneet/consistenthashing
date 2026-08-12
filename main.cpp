using namespace std;
#include <algorithm>
#include <sstream>
#include <vector>
#include <map>
#include <unordered_map>
#include <numeric>
#include <string>
#include <iostream>
// TODO (why-ch): implement per the lesson description.

using namespace std;

u_int64_t hsum(string &s)
{
    u_int64_t hash = std::accumulate(s.begin(), s.end(), uint64_t{0}, [](uint64_t sum, char c)
                                     { return sum + static_cast<unsigned char>(c); });
    return hash;
}

void createworkingset(std::vector<string> &keys, std::map<string, u_int64_t> &wtohash)
{
    for (auto &key : keys)
    {
        wtohash[key] = hsum(key);
    }
}

int main()
{
    string line;
    std::map<std::string, u_int64_t> stohash;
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

        if (tokens[0] == "KEYS")
        {
            tokens.erase(tokens.begin());
            std::sort(tokens.begin(), tokens.end());
            createworkingset(tokens, stohash);
        }
        else
        {
            int moved = 0;
            size_t nodes = static_cast<size_t>(std::stoul(tokens[1]));
            for (const auto &[key, val] : stohash)
            {
                size_t temp = val % nodes;
                if (tokens[0] == "AFTER")
                {
                    if (lastbefore.find(key) != lastbefore.end() && lastbefore[key] != temp)
                        moved += 1;
                }
                else if (tokens[0] == "BEFORE")
                {
                    lastbefore[key] = temp;
                }
                cout << key << ": " << temp << std::endl;
            }
            if (tokens[0] == "AFTER")
            {
                cout << "moved=" << moved << std::endl;
            }
        }
    }
}
