#include "public.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string.h>
// 省   站号  站名 纬度   经度  海拔高度
struct Mtstation
{
	char province[128];
	char stationID[50];
	char stationName[128];
	double latitude;
	double longitude;
	double altitude;
};
bool loadStation(std::vector<Mtstation>& list, char* fileName);
int main(int argc, char* argv[])
{
	if (argc != 3)
	{
		std::cout << "Using:./main <inputFile> <outputFile>" << std::endl;
		return 0;
	}
	std::vector<Mtstation> list;
	bool res = loadStation(list, argv[1]);
	// for (const auto& station : list)
	// {
	// 	std::cout << station.province << "  ";
	// 	std::cout << station.stationID << "  ";
	// 	std::cout << station.stationName << "  ";
	// 	std::cout << station.latitude << "  ";
	// 	std::cout << station.longitude << "  ";
	// 	std::cout << station.altitude << std::endl;
	// }
	return 0;
}
bool loadStation(std::vector<Mtstation>& list, char* fileName)
{
	std::ifstream ifs;
	ifs.open(fileName, std::ios_base::in);
	if (ifs.good() == false)
	{
		LogMessage("Input file open faild");
		return false;
	}
	char buffer[1024] = {0};
	ifs.getline(buffer, sizeof(buffer));
	std::cout << buffer << std::endl;
	StringSplitter splitter;
	while (true)
	{
		memset(buffer, 0, sizeof(buffer));
		ifs.getline(buffer, sizeof(buffer));
		if (ifs.good() == false)
			break;
		splitter.split(buffer, ",");
		Mtstation station;
		strcpy(station.province, splitter[0].data());
		strcpy(station.stationID, splitter[1].data());
		strcpy(station.stationName, splitter[2].data());
		station.latitude = std::stod(splitter[3]);
		station.longitude = std::stod(splitter[4]);
		station.altitude = std::stod(splitter[5]);
		list.push_back(station);
	}
	return true;
}