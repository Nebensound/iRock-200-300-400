#ifndef IO_SCALE_H
#define IO_SCALE_H
class scale // class to store the nessesary values to apply the scale to the input
{
private:
    int m_lowist = 0,  // x value of the lower point given
        m_lowref = 0,  // y value of the lower point given
        m_highist = 1, // x value of the upper point given
        m_highref = 1; // y value of the upper point given
    int gradient();    // the calculated gradient for the given points
    int offset();      // the calculated offset for the given points
public:
    scale(int lowist,   // x value of the lower point given
          int lowref,   // y value of the lower point given
          int highist,  // x value of the upper point given
          int highref); // y value of the upper point given
    scale();
    ~scale();
    int calcscale(int value); // method to apply scale to given value
};

#endif // IO_SCALE_H