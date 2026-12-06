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
bool generateObservationalFile(std::vector<ObservationalData>& oblist, const std::string& pathName);
int main(int argc, char* argv[])
{
	if (argc != 3)
	{
		std::cout << "Using:./gendata <inputFile> <outputFile>" << std::endl;
		return 0;
	}
	std::vector<Mtstation> list;
	bool res = loadStation(list, argv[1]);
	std::vector<ObservationalData> oblist;
	generateObservationalData(list, oblist);
	bool ret = generateObservationalFile(oblist, "/home/duanchenggang/projects/back_server/idc/obdata");
	if (ret == false)
		LogMessage("File generation failed");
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
	// std::cout << buffer << std::endl;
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
bool generateObservationalFile(std::vector<ObservationalData>& oblist, const std::string& pathName)
{
	bool res = createDirectory(pathName, false);
	if (res == false)
		return false;
	std::string timeStampCSV = "_" + getTime("yyyymmddhhmiss");
	std::string fileName = pathName + "/obData" + timeStampCSV + ".csv";
	std::ofstream ofs;
	ofs.open(fileName, std::ios_base::out);
	ofs << "站点代码,数据时间,气温,气压,相对湿度,风向,风速,降雨量,能见度\n";
	for (const auto& obdata : oblist)
	{
		ofs << obdata.stcode << ',' << obdata.obtime << ',' << obdata.temperature << ',' << obdata.pressure << ','
		    << obdata.rehumidity << ',' << obdata.windDirection << ',' << obdata.windSpeed << ',' << obdata.precipitation
		    << ',' << obdata.visibility << '\n';
		if (ofs.good() == false)
		{
			LogMessage("An error occurred while writing to the file");
			return false;
		}
	}
	ofs.close();
	std::string timeStampXML = "_" + getTime("yyyymmddhhmiss");
	fileName = pathName + "/obData" + timeStampXML + ".xml";
	ofs.open(fileName, std::ios_base::out);
	ofs << "<data>";
	for (const auto& obdata : oblist)
	{
		ofs << "<stcode>" << obdata.stcode << "</stcode>" << "<obtime>" << obdata.obtime << "</obtime>" << "<temperature>"
		    << obdata.temperature << "</temperature>" << "<pressure>" << obdata.pressure << "</pressure>" << "<rehumidity>"
		    << obdata.rehumidity << "</rehumidity>" << "<windDirection>" << obdata.windDirection << "</windDirection>"
		    << "<windSpeed>" << obdata.windSpeed << "</windSpeed>" << "<precipitation>" << obdata.precipitation
		    << "</precipitation>" << "<visibility>" << obdata.visibility << "</visibility><endl/>";
		if (ofs.good() == false)
		{
			LogMessage("An error occurred while writing to the file");
			return false;
		}
	}
	ofs << "</data>";
	ofs.close();
	std::string timeStampJSON = "_" + getTime("yyyymmddhhmiss");
	fileName = pathName + "/obData" + timeStampJSON + ".json";
	ofs.open(fileName, std::ios_base::out);
	ofs << "{" << "\"data\": [";
	for (int i = 0; i < oblist.size(); i++)
	{
		char buffer[1024];
		memset(buffer, 0, sizeof(buffer));
		char stcode[32] = {0};
		strcpy(stcode, oblist[i].stcode);
		char obtime[32] = {0};
		strcpy(obtime, oblist[i].obtime);
		char temperature[32] = {0};
		strcpy(temperature, std::to_string(oblist[i].temperature).data());
		char pressure[32] = {0};
		strcpy(pressure, std::to_string(oblist[i].pressure).data());
		char rehumidity[32] = {0};
		strcpy(rehumidity, std::to_string(oblist[i].rehumidity).data());
		char windDirection[32] = {0};
		strcpy(windDirection, std::to_string(oblist[i].windDirection).data());
		char windSpeed[32] = {0};
		strcpy(windSpeed, std::to_string(oblist[i].windSpeed).data());
		char precipitation[32] = {0};
		strcpy(precipitation, std::to_string(oblist[i].precipitation).data());
		char visibility[32] = {0};
		strcpy(visibility, std::to_string(oblist[i].visibility).data());
		snprintf(buffer, sizeof(buffer),
		         "{\"stcode\": \"%s\",\"obtime\": \"%s\",\"temperature\": \"%s\",\"pressure\": \"%s\",\"rehumidity\": "
		         "\"%s\",\"windDirection\": \"%s\",\"windSpeed\": \"%s\",\"precipitation\": \"%s\",\"visibility\": "
		         "\"%s\"}",
		         stcode, obtime, temperature, pressure, rehumidity, windDirection, windSpeed, precipitation, visibility);
		ofs << buffer;
		if (i != oblist.size() - 1)
			ofs << ',';
		if (ofs.good() == false)
		{
			LogMessage("An error occurred while writing to the file");
			return false;
		}
	}
	ofs << "]" << "}";
	ofs.close();
	return ofs.good();
}