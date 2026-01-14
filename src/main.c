#include <stdio.h>
#include <stdlib.h>

#include <sys/time.h>	// For gettimeofday()
#include <stddef.h>	// For NULL
#include <time.h>

#include "platform.h"

// prototypes
long currentMillis();


int main()
{
    if(start_platform() != 0) exit(1);

    long start = 0;
    long stop = 0;

    start = currentMillis();
    
    while(1)
    {
        eventsearch();
        stop = currentMillis();

        if(stop - start > 1000/100)
        {
            Cycle();
            start = currentMillis();
        }
        Init_scene(0);
    }
}

long currentMillis() 
{
	struct timeval tp;

	gettimeofday(&tp, NULL);
	return tp.tv_sec * 1000 + tp.tv_usec / 1000;
	// Convert the seconds to milliseconds by multiplying by 1000
	// Convert the microseconds to milliseconds by dividing by 1000
}