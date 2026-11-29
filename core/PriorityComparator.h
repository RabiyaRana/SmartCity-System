
#ifndef PRIORITYCOMPARATOR_H
#define PRIORITYCOMPARATOR_H
#include "Incident.h"
struct PriorityComparator
{ //compares two incidents based on their priority
    //function object 
    bool operator()(const Incident* a, const Incident* b) const
    {  //Priority Rules;
		// 1. Higher severity incidents have higher priority
		
		
        if (a->severity != b->severity)
            return a->severity > b->severity;
        //2. If severity is the same, smallest timestamp incidents have higher priority
        if (a->timestamp != b->timestamp)
            return a->timestamp < b->timestamp;
        //3. If severity and timestamp are the same smallest incident ID has higher priority
        return a->id < b->id;
    }
};

#endif
