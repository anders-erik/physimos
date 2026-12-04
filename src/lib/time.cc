
#include "time.hh"


uint64_t Time::get_unix_epoch_ms()
{
    uint64_t time_ms = 0;

    struct timeval tv;
    gettimeofday(&tv, NULL);

    time_ms = (uint64_t) tv.tv_sec * 1000;

    // time_ms += ((double)tv.tv_usec) / 1000000.0;
    time_ms +=  (uint64_t) (tv.tv_usec / 1000);

    return time_ms;
}

