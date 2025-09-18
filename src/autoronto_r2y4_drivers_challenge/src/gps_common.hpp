#define NORTH 43.7818
#define WEST 79.4654

#include <math.h> // For sqrt(), pow(), abs()

// Calculate distance from center
double distance_from_center(double latitude, double longitude) 
{
    return sqrt(pow(latitude - NORTH, 2) + pow(longitude - WEST, 2));
}