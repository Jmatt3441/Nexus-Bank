#include "DateTime.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;

string getDateTime()
{
	auto now = chrono::system_clock::now();

	time_t currentTime = chrono::system_clock::to_time_t(now);

	tm localTime{};

	localtime_s(&localTime, &currentTime);

	stringstream dateTime;

	dateTime << put_time(&localTime, "%m/%d/%Y %I:%M %p");

	return dateTime.str();
} 