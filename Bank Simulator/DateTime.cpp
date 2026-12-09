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

	#ifdef _WIN32
	localtime_s(&localTime, &currentTime);
#else
	localtime_r(&currentTime, &localTime);
#endif

	stringstream dateTime;

	dateTime << put_time(&localTime, "%m/%d/%Y %I:%M %p");

	return dateTime.str();
} 