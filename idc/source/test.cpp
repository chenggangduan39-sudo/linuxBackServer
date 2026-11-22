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
struct ObservationalData
{
	char stcode[32];   // 站点代码
	char obtime[32];   // 数据时间
	int temperature;   // 气温,单位：0.1摄氏度
	int pressure;      // 气压，单位：0.1百帕
	int rehumidity;    // 相对湿度
	int windDirection; // 风向
	int windSpeed;     // 风速
	int precipitation; // 降雨量
	int visibility;    // 能见度
};
bool loadStation(std::vector<Mtstation>& list, char* fileName);
void generateObservationalData(const std::vector<Mtstation>& list, std::vector<ObservationalData>& oblist);
int main(int argc, char* argv[])
{
	if (argc != 3)
	{
		std::cout << "Using:./main <inputFile> <outputFile>" << std::endl;
		return 0;
	}
	std::vector<Mtstation> list;
	bool res = loadStation(list, argv[1]);
	std::vector<ObservationalData> oblist;
	generateObservationalData(list, oblist);
	// for (const auto& station : list)
	// {
	// 	std::cout << station.province << "  ";
	// 	std::cout << station.stationID << "  ";
	// 	std::cout << station.stationName << "  ";
	// 	std::cout << station.latitude << "  ";
	// 	std::cout << station.longitude << "  ";
	// 	std::cout << station.altitude << std::endl;
	// }
	// std::cout << "气象观测数据如下" << std::endl;
	// for (const auto& obdata : oblist)
	// {
	// 	std::cout << obdata.stcode << "  ";
	// 	std::cout << obdata.obtime << "  ";
	// 	std::cout << obdata.temperature << "  ";
	// 	std::cout << obdata.pressure << "  ";
	// 	std::cout << obdata.rehumidity << "  ";
	// 	std::cout << obdata.windDirection << "  ";
	// 	std::cout << obdata.windSpeed << "  ";
	// 	std::cout << obdata.precipitation << "  ";
	// 	std::cout << obdata.visibility << std::endl;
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
void generateObservationalData(const std::vector<Mtstation>& list, std::vector<ObservationalData>& oblist)
{
	srand(time(nullptr));
	for (const auto& mtstation : list)
	{
		ObservationalData obdata;
		strcpy(obdata.stcode, mtstation.stationID);
		std::string obtime = getTime();
		strcpy(obdata.obtime, obtime.data());
		obdata.temperature = rand() % 350 + 1;
		obdata.pressure = rand() % 265 + 10000;
		obdata.rehumidity = rand() % 100 + 1;
		obdata.windDirection = rand() % 360 + 1;
		obdata.windSpeed = rand() % 150 + 1;
		obdata.precipitation = rand() % 16 + 1;
		obdata.visibility = rand() % 5001 + 100000;
		oblist.push_back(obdata);
	}
}