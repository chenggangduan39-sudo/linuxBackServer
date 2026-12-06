#include "public.h"
#include <iostream>
int main()
{
	std::string time = getTime("yyyymmddhhmiss");
	std::cout << time << std::endl;
	return 0;
}