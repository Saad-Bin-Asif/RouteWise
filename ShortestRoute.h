#pragma once
#include <string>
#include "CityNetwork.h"
using namespace std;

class ShortestRoute
{
public:
    static void findShortestPath(const CityNetwork &network, const string &src, const string &dest);
};