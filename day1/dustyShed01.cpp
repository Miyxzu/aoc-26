#define LOADER_NO_MAIN
#include "../loader.cpp"
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <array>
#include <climits>

using namespace std;

array<int, 3> top3IDs(const unordered_map<int, int> &ids)
{
    array<int, 3> topId{-1, -1, -1};
    array<int, 3> topCount{0, 0, 0};

    for (const auto &[id, count] : ids)
    {
        for (int s = 0; s < 3; ++s)
        {
            if (count > topCount[s] || (count == topCount[s] && id < topId[s]))
            {
                for (int t = 2; t > s; --t)
                {
                    topCount[t] = topCount[t - 1];
                    topId[t] = topId[t - 1];
                }
                topCount[s] = count;
                topId[s] = id;
                break;
            }
        }
    }
    return topId;
}

array<int, 3> bottom3IDs(const unordered_map<int, int> &ids)
{
    array<int, 3> bottomId{-1, -1, -1};
    array<int, 3> bottomCount{INT_MAX, INT_MAX, INT_MAX};

    for (const auto &[id, count] : ids)
    {
        for (int s = 0; s < 3; ++s)
        {
            if (count < bottomCount[s] || (count == bottomCount[s] && id < bottomId[s]))
            {
                for (int t = 2; t > s; --t)
                {
                    bottomCount[t] = bottomCount[t - 1];
                    bottomId[t] = bottomId[t - 1];
                }
                bottomCount[s] = count;
                bottomId[s] = id;
                break;
            }
        }
    }
    return bottomId;
}

int main(int argc, char const *argv[])
{
    // Write comment later
    string input;
    if (argc > 1 && string(argv[1]) == "-")
        input.assign(istreambuf_iterator<char>(cin), {});
    else if (argc > 1)
        for (int i = 1; i < argc; ++i)
        {
            input += string(argv[i]) + " ";
        }
    else
        input = aoc::load_input(__FILE__);

    istringstream in(input);

    // Create Hashmap
    unordered_map<int, int> ids;

    // Go through input
    int id;
    while (in >> id)
    {
        if (ids.find(id) != ids.end())
        {
            ++ids[id];
        }
        else
        {
            ids.insert({id, 1});
        }
    }

    auto topId = top3IDs(ids);
    auto bottomId = bottom3IDs(ids);

    long long product = 1;
    for (int s = 0; s < 3; ++s)
        if (topId[s] != -1)
            product *= topId[s];
    cout << "Product of top 3 IDs: " << product << endl;

    product = 1;
    for (int s = 0; s < 3; ++s)
        if (bottomId[s] != -1)
            product *= bottomId[s];
    cout << "Product of bottom 3 IDs: " << product << endl;
}