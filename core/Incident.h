
#ifndef INCIDENT_H
#define INCIDENT_H
#include <string>
using namespace std;
struct Incident
{ //unique incident ID
    int id;
	// ID of the junction where the incident occurred
    int junctionID;
	//e.g . FIRE, ACCIDENT, FLOOD, EARTHQUAKE
    string category;
	//from 1 to 5, where 5 is the most severe
    int severity;
	//timestamp of the incident
    int timestamp;
	//status of the incident, e.g. REPORTED / PENDING
	//every incident at start will have a status of REPORTED and will change to PENDING when the incident is being handled
    string status;
};

#endif
