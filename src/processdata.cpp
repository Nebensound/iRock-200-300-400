#include "processdata.h"
#include "Arduino.h"
#include "TaskManagerIO.h"
#include "setup.h"
#include "readsensor.h"

// Time to repeat button prossedure
    unsigned int timebutton = timedigital;

    // Time to repeat status prossedure
    unsigned int timestatus = timeanalog;

    // Time to repeat status prossedure
    unsigned int timebalancer = 10000;

void processdata()
{
    // Sceduale apropiate tasks
    taskManager.scheduleFixedRate(timebutton, checkbutton);
    taskManager.scheduleFixedRate(timestatus, definestatus);
    taskManager.scheduleFixedRate(timebalancer, controlcharging);
}

// Checks the status of the buttons and takte action on buttonpress
void checkbutton()
{
    if (digitalinputs[GPI_1].values.last != digitalinputs[GPI_1].values.plain() && digitalinputs[GPI_1].values.plain())
    {
        digitaloutputs[GPI_1].toggel();
        digitaloutputs[LED4].toggel();
    }
    if (digitalinputs[GPI_2].values.last != digitalinputs[GPI_2].values.plain() && digitalinputs[GPI_2].values.plain())
    {
        digitaloutputs[GPO_Load_sw].toggel();
        digitaloutputs[LED3].toggel();
    }
}

// Defines the actual status the system is in
void definestatus()
{
    for (byte i = 0; i < DisconnectUnitsEnd; i++)
    {
        switch (i)
        {
        case finalshutoff:
            for (byte j = 0; j < AnalogInputNumbersEnd; j++)
            {
                Errors[i].status = Errors[i].laststatus;
                Errors[i].status = false;
                if (analoginputs[j].finalshutoff.status(analoginputs[j].calvalue()))
                {
                    Errors[i].status = true;
                    Errors[i].errorcode[0] = analoginputs[j].finalshutoff.errorcode;
                    Errors[i].errorcode[1] = i;
                }
            }
            break;
        case chargedisconnect:
            for (byte j = 0; j < AnalogInputNumbersEnd; j++)
            {
                Errors[i].status = Errors[i].laststatus;
                Errors[i].status = false;
                if (analoginputs[j].chargedisconnect.status(analoginputs[j].calvalue()))
                {
                    Errors[i].status = true;
                    Errors[i].errorcode[0] = analoginputs[j].chargedisconnect.errorcode;
                    Errors[i].errorcode[1] = i;
                }
            }
            break;
        case loaddisconnect:
            for (byte j = 0; j < AnalogInputNumbersEnd; j++)
            {
                Errors[i].status = Errors[i].laststatus;
                Errors[i].status = false;
                if (analoginputs[j].loaddisconnect.status(analoginputs[j].calvalue()))
                {
                    Errors[i].status = true;
                    Errors[i].errorcode[0] = analoginputs[j].loaddisconnect.errorcode;
                    Errors[i].errorcode[1] = i;
                }
            }
            break;
        case loadswdisconnect:
            for (byte j = 0; j < AnalogInputNumbersEnd; j++)
            {
                Errors[i].status = Errors[i].laststatus;
                Errors[i].status = false;
                if (analoginputs[j].loadswdisconnect.status(analoginputs[j].calvalue()))
                {
                    Errors[i].status = true;
                    Errors[i].errorcode[0] = analoginputs[j].loadswdisconnect.errorcode;
                    Errors[i].errorcode[1] = i;
                }
            }
            break;

        default:
            break;
        }
    }

    // Do Final Shut Off
    if (Errors[finalshutoff].status && Errors[finalshutoff].laststatus != Errors[finalshutoff].status)
    {
        digitaloutputs[MR_Off].blink(1000);
        Serial.println("ERROR: Final Shutoff (");
    }

    // Do loaddisconnect
    if (Errors[loaddisconnect].status)
    {
        digitaloutputs[GPO_Load].setvalue(LOW);
        Serial.println("ERROR: loaddisconnect");
    }
    else if (!Errors[loaddisconnect].status)
    {
        digitaloutputs[GPO_Load].setvalue(HIGH);
    }

    // Do loadswdisconnect
    if (Errors[loadswdisconnect].status)
    {
        digitaloutputs[GPO_Load_sw].setvalue(LOW);
        Serial.println("ERROR: loadswdisconnect");
    }
    else if (!Errors[loadswdisconnect].status)
    {
        digitaloutputs[GPO_Load_sw].setvalue(HIGH);
    }

    // Do chargedisconnect
    if (Errors[chargedisconnect].status)
    {
        digitaloutputs[GPO_Load_sw].setvalue(LOW);
        Serial.println("ERROR: chargedisconnect");
    }
    else if (!Errors[chargedisconnect].status)
    {
        digitaloutputs[GPO_Load_sw].setvalue(HIGH);
    }

    // switch LED 4
    if (Errors[chargedisconnect].status || Errors[loaddisconnect].status || Errors[loadswdisconnect].status || Errors[finalshutoff].status)
    {
        digitaloutputs[LED4].setvalue(HIGH);
    }
    else if (!Errors[chargedisconnect].status && !Errors[loaddisconnect].status && !Errors[loadswdisconnect].status && !Errors[finalshutoff].status)
    {
        digitaloutputs[LED4].setvalue(LOW);
    }
}

// Shorts cells to make even current
void controlcharging()
{
    int mean = (analoginputs[MP_C1].calvalue() + analoginputs[MP_C2].calvalue() + analoginputs[MP_C3].calvalue() + analoginputs[MP_C4].calvalue()) / 4;
    for (byte i = 0; i < 4; i++)
    {
        if (analoginputs[MP_C1 + i].calvalue() + 1 / 100 * powint(10, DIGETS) > mean)
        {
            digitaloutputs[BU_C1 + 1].blink(timebalancer*9/10);
        }
    }
    taskManager.yieldForMicros(timebalancer*95/100);
}