#ifndef IO_SCALE_H
#define IO_SCALE_H
#include "setup.h"

struct scaledata
{
    const int m_lowref = 0 * powint(10, DIGETS);  // (x1) x value of the lower point given
    const int m_lowist = 0 * powint(10, DIGETS);  // (y1) y value of the lower point given
    const int m_highref = 1 * powint(10, DIGETS); // (x2) x value of the upper point given
    const int m_highist = 1 * powint(10, DIGETS); // (y2) y value of the upper point given
};

class scale // class to store the nessesary values to apply the scale to the input
{
private:
    const struct scaledata *m_data; // data for the class
public:
    scale(const struct scaledata *data);
    ~scale();
    int calcscale(int value); // method to apply scale to given value
};

#endif // IO_SCALE_H