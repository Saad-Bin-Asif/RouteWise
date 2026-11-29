#pragma once
#include <string>
#include "CityNetwork.h"
using namespace std;

class NetworkExploration
{
public:
    static void BFS(const CityNetwork &network, const string &startLocation);
    static void DFS(const CityNetwork &network, const string &startLocation);
    static void checkReachability(const CityNetwork &network, const string &src, const string &dest);
};