#include "processdata.h"
#include "Arduino.h"
#include "TaskManagerIO.h"
#include "setup.h"
#include "readsensor.h"

void processdata()
{
    // Time to repeat button prossedure
    unsigned int timebutton = timedigital;

    // Time to repeat status prossedure
    unsigned int timestatus = timeanalog;

    // Sceduale apropiate tasks
    taskManager.scheduleFixedRate(timebutton, checkbutton);
    taskManager.scheduleFixedRate(timestatus, definestatus);
}

// Checks the status of the buttons and takte action on buttonpress
void checkbutton()
{
    for (byte i = 0; i < numberofdigitalinputs; i++)
    {
        if (digitalinputs[i].button)
        {
            if (digitalinputs[i].pin == GPI_1 && digitalvalues[i].last != digitalvalues[i].com && digitalvalues[i].com == true)
            {

                digitalWrite(GPO_Load, !digitalRead(GPO_Load));
                digitalWrite(LED4, !digitalRead(LED4));
            }
            if (digitalinputs[i].pin == GPI_2 && digitalvalues[i].last != digitalvalues[i].com && digitalvalues[i].com == true)
            {
                digitalWrite(GPO_Load_sw, !digitalRead(GPO_Load_sw));
                digitalWrite(LED3, !digitalRead(LED3));
            }
        }
    }
}

// Defines the actual status the system is in
void definestatus()
{

    digitalWrite(LED5, HIGH);
    struct Limits limits;
    byte mode;
    enum Mode
    {
        charging,
        discharging
    };
    for (byte i = 0; i < numberofanaloginputs; i++)
    {
        if (analoginputs[i].pin == AD_Shunt)
        {
            if (analogvalues[i].com > 0)
            {
                mode = charging;
            }
            else
            {
                mode = discharging;
            }
        }
    }
    for (byte i = 0; i < numberofanaloginputs; i++)
    {
        if (analoginputs[i].pin == MP_Charge)
        {
            for (byte j = 0; j < numberofanaloginputs; j++)
            {
                if (analoginputs[j].pin == MP_Batt_U)
                {
                    limits.lowRecover = analogvalues[j].com * powint(10, DIGETS);
                }
            }
            limits.lowOff = 11 * powint(10, DIGETS);
            chargedisconnect.chargeU = range(i, limits, chargedisconnect.chargeU, lower);
        }
        if (analoginputs[i].pin == AD_Shunt)
        {
            limits.highOff = 220 * powint(10, DIGETS);
            limits.highRecover = 160 * powint(10, DIGETS);
            limits.lowOff = -220 * powint(10, DIGETS);
            limits.lowRecover = -160 * powint(10, DIGETS);
            finalshutoff.shunt = range(i, limits, finalshutoff.shunt);
            if (mode == charging)
            {
                loaddisconnect.shunt = false;
                limits.highOff = 200 * powint(10, DIGETS);
                limits.highRecover = 160 * powint(10, DIGETS);
                chargedisconnect.shunt = range(i, limits, chargedisconnect.shunt, upper);
            }
            else
            {
                chargedisconnect.shunt = false;
                limits.lowOff = -200 * powint(10, DIGETS);
                limits.lowRecover = -160 * powint(10, DIGETS);
                loaddisconnect.shunt = range(i, limits, loaddisconnect.shunt, lower);
                limits.lowOff = -180 * powint(10, DIGETS);
                limits.lowRecover = -160 * powint(10, DIGETS);
                loadswdisconnect.shunt = range(i, limits, loadswdisconnect.shunt, lower);
            }
        }

        if (analoginputs[i].pin == MP_C1)
        {
            limits.highOff = 4 * powint(10, DIGETS);
            limits.highRecover = 4 * powint(10, DIGETS);
            limits.lowOff = 2.6 * powint(10, DIGETS);
            limits.lowRecover = 2.6 * powint(10, DIGETS);
            finalshutoff.C1 = range(i, limits, finalshutoff.C1);
            if (mode == charging)
            {
                loaddisconnect.C1 = false;
                limits.highOff = 3.9 * powint(10, DIGETS);
                limits.highRecover = 3.5 * powint(10, DIGETS);
                chargedisconnect.C1 = range(i, limits, chargedisconnect.C1, upper);
            }
            else
            {
                chargedisconnect.C1 = false;
                limits.lowOff = 2.8 * powint(10, DIGETS);
                limits.lowRecover = 3.2 * powint(10, DIGETS);
                loaddisconnect.C1 = range(i, limits, loaddisconnect.C1, lower);
                limits.lowOff = 2.9 * powint(10, DIGETS);
                limits.lowRecover = 3.3 * powint(10, DIGETS);
                loadswdisconnect.C1 = range(i, limits, loadswdisconnect.C1, lower);
            }
        }
        if (analoginputs[i].pin == MP_C2)
        {
            limits.highOff = 4 * powint(10, DIGETS);
            limits.highRecover = 4 * powint(10, DIGETS);
            limits.lowOff = 2.6 * powint(10, DIGETS);
            limits.lowRecover = 2.6 * powint(10, DIGETS);
            finalshutoff.C2 = range(i, limits, finalshutoff.C2);
            if (mode == charging)
            {
                loaddisconnect.C2 = false;
                limits.highOff = 3.9 * powint(10, DIGETS);
                limits.highRecover = 3.5 * powint(10, DIGETS);
                chargedisconnect.C2 = range(i, limits, chargedisconnect.C2, upper);
            }
            else
            {
                chargedisconnect.C2 = false;
                limits.lowOff = 2.8 * powint(10, DIGETS);
                limits.lowRecover = 3.2 * powint(10, DIGETS);
                loaddisconnect.C2 = range(i, limits, loaddisconnect.C2, lower);
                limits.lowOff = 2.9 * powint(10, DIGETS);
                limits.lowRecover = 3.3 * powint(10, DIGETS);
                loadswdisconnect.C2 = range(i, limits, loadswdisconnect.C2, lower);
            }
        }
        if (analoginputs[i].pin == MP_C3)
        {
            limits.highOff = 4 * powint(10, DIGETS);
            limits.highRecover = 4 * powint(10, DIGETS);
            limits.lowOff = 2.6 * powint(10, DIGETS);
            limits.lowRecover = 2.6 * powint(10, DIGETS);
            finalshutoff.C3 = range(i, limits, finalshutoff.C3);
            if (mode == charging)
            {
                loaddisconnect.C3 = false;
                limits.highOff = 3.9 * powint(10, DIGETS);
                limits.highRecover = 3.5 * powint(10, DIGETS);
                chargedisconnect.C3 = range(i, limits, chargedisconnect.C3, upper);
            }
            else
            {
                chargedisconnect.C3 = false;
                limits.lowOff = 2.8 * powint(10, DIGETS);
                limits.lowRecover = 3.2 * powint(10, DIGETS);
                loaddisconnect.C3 = range(i, limits, loaddisconnect.C3, lower);
                limits.lowOff = 2.9 * powint(10, DIGETS);
                limits.lowRecover = 3.3 * powint(10, DIGETS);
                loadswdisconnect.C3 = range(i, limits, loadswdisconnect.C3, lower);
            }
        }
        if (analoginputs[i].pin == MP_C4)
        {
            limits.highOff = 4 * powint(10, DIGETS);
            limits.highRecover = 4 * powint(10, DIGETS);
            limits.lowOff = 2.6 * powint(10, DIGETS);
            limits.lowRecover = 2.6 * powint(10, DIGETS);
            finalshutoff.C4 = range(i, limits, finalshutoff.C4);
            if (mode == charging)
            {
                loaddisconnect.C4 = false;
                limits.highOff = 3.9 * powint(10, DIGETS);
                limits.highRecover = 3.5 * powint(10, DIGETS);
                chargedisconnect.C4 = range(i, limits, chargedisconnect.C4, upper);
            }
            else
            {
                chargedisconnect.C4 = false;
                limits.lowOff = 2.8 * powint(10, DIGETS);
                limits.lowRecover = 3.2 * powint(10, DIGETS);
                loaddisconnect.C4 = range(i, limits, loaddisconnect.C4, lower);
                limits.lowOff = 2.9 * powint(10, DIGETS);
                limits.lowRecover = 3.3 * powint(10, DIGETS);
                loadswdisconnect.C4 = range(i, limits, loadswdisconnect.C4, lower);
            }
        }
        if (analoginputs[i].pin == AD_Load)
        {
            limits.lowOff = -200 * powint(10, DIGETS);
            limits.lowRecover = -160 * powint(10, DIGETS);
            loaddisconnect.load = range(i, limits, loaddisconnect.load, lower);
            chargedisconnect.load = false;
            loadswdisconnect.load = false;
            finalshutoff.load = false;
        }
        if (analoginputs[i].pin == AD_Load_sw)
        {
            limits.lowOff = -50 * powint(10, DIGETS);
            limits.lowRecover = -40 * powint(10, DIGETS);
            loadswdisconnect.loadsw = range(i, limits, loadswdisconnect.loadsw, lower);
            chargedisconnect.loadsw = false;
            loaddisconnect.loadsw = false;
            finalshutoff.loadsw = false;
        }
        if (analoginputs[i].pin == AD_Charge)
        {
            limits.highOff = 200 * powint(10, DIGETS);
            limits.highRecover = 160 * powint(10, DIGETS);
            chargedisconnect.charge = range(i, limits, chargedisconnect.charge, upper);
            loadswdisconnect.charge = false;
            loaddisconnect.charge = false;
            finalshutoff.charge = false;
        }
    }
    // Do Final Shut Off
    if (finalshutoff.all() && finalshutoff.all_last != finalshutoff.all())
    {
        digitalWrite(MR_Off, HIGH);
        taskManager.scheduleOnce(
            1000, []
            { digitalWrite(MR_Off, LOW); },
            TIME_MILLIS);
        digitalWrite(LED4, HIGH);
        //Serial.println("ERROR: Final Shutoff");
    }
    else if (!finalshutoff.all() && finalshutoff.all_last != finalshutoff.all())
    {
        digitalWrite(MR_On, HIGH);
        taskManager.scheduleOnce(
            1000, []
            { digitalWrite(MR_On, LOW); },
            TIME_MILLIS);
        digitalWrite(LED4, LOW);
    }
    finalshutoff.all_last = finalshutoff.all();

    // Do loaddisconnect
    if (loaddisconnect.all())
    {
        digitalWrite(GPO_Load, LOW);
        digitalWrite(LED4, HIGH);
        //Serial.println("ERROR: loaddisconnect");
    }
    else if (!loaddisconnect.all())
    {
        digitalWrite(GPO_Load, HIGH);
        digitalWrite(LED4, LOW);
    }
    loaddisconnect.all_last = loaddisconnect.all();

    // Do loadswdisconnect
    if (loadswdisconnect.all())
    {
        digitalWrite(GPO_Load_sw, LOW);
        digitalWrite(LED4, HIGH);
        //Serial.println("ERROR: loadswdisconnect");
    }
    else if (!loadswdisconnect.all())
    {
        digitalWrite(GPO_Load_sw, HIGH);
        digitalWrite(LED4, LOW);
    }
    loadswdisconnect.all_last = loadswdisconnect.all();

    // Do chargedisconnect
    if (chargedisconnect.all())
    {
        digitalWrite(GPO_Charge, LOW);
        digitalWrite(LED4, HIGH);
        //Serial.println("ERROR: chargedisconnect");
    }
    else if (!finalshutoff.all())
    {
        digitalWrite(GPO_Charge, HIGH);
        digitalWrite(LED4, LOW);
    }
    chargedisconnect.all_last = chargedisconnect.all();

    taskManager.scheduleOnce(
        10, []
        { digitalWrite(LED5, LOW); },
        TIME_MILLIS);
}

// Shorts cells to make even current
void controlcharging()
{
    struct Batterys
    {
        byte pin;
        AnalogValue battery;
    };

    byte batterys[4] = {MP_C1, MP_C2, MP_C3, MP_C4};
    int maxcell = 0;
    for (byte i = 0; i < 4 - 1; i++)
    {
        if (maxcell < batterys[i])
        {
            maxcell = batterys[i];
        }
    }
}