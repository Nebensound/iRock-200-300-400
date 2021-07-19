#ifndef IO_SCALE_H
#define IO_SCALE_H
#include "setup.h"

struct scaledata
{
    const int m_lowref = 0 * DIGETS_F;  // (x1) x value of the lower point given
    const int m_lowist = 0 * DIGETS_F;  // (y1) y value of the lower point given
    const int m_highref = 1 * DIGETS_F; // (x2) x value of the upper point given
    const int m_highist = 1 * DIGETS_F; // (y2) y value of the upper point given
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
extern const struct scaledata defaultscaledata;

#endif // IO_SCALE_H