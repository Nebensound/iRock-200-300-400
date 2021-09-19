#include "cli.h"

// Reference value for maximum human-machine reaction delay
#define SERIAL_POLL_INTERVAL_MS 300

// TODO: Store *not here*
const String COMMON_HELP = F("\nSyntax: COMMAND VALUE_1 VALUE_2 ... -flag_1 -flag_2 ...\n Available commands: read, write, info, config\nFlags:\n    -f [p|j], --format [plain|json]: Formats the generated outout in the specified format (plain-text or json).\n    -h, --help: Displays additional help for the command.\n    -i, --interval: Specifies the value monitor polling interval in seconds.\n");
const String READ_HELP = F("\nReads the specified values, either once or periodically and prints them to the output serial.\nSyntax: READ VALUE_1 VALUE_2 ... -f[--format]\nAvailable VALUES: *TODO*\nFlags:\n    -f [p|j], --format [plain|json]: Formats the generated outout in the specified format (plain-text or json).\n    -i, --interval: Specifies the value monitor polling interval in seconds.\n    -h, --help: Displays this help.\n");
const String WRITE_HELP = F("\nWrites the specified value\nSyntax: WRITE VALUE\nAvailable VALUES: *TODO*\nFlags:\n    -h, --help: Displays this help.\n");
const String INFO_HELP = F("\nDisplays information about *TODO*\nSyntax: INFO VALUE ... -f[--format]\nAvailable VALUES: *TODO*\nFlags:\n    -f [p|j], --format [plain|json]: Formats the generated outout in the specified format (plain-text or json).\n    -h, --help: Displays this help.\n");
const String CONFIG_HELP = F("\nUpdates the system configuration\nSyntax: CONFIG VALUE SETTING\nAvailable VALUES: *TODO*\nFlags:\n    -h, --help: Displays this help.\n");

volatile uint8_t wip = 0;
volatile uint8_t taskId;

/**
 * @brief Schedules the CLI watcher. 
 */
void Cli::setup()
{
    taskId = taskManager.scheduleFixedRate(SERIAL_POLL_INTERVAL_MS, this);
    Serial.println("Setup CLI complete");
}

/**
 * @brief Processes CLI input.
 * 
 * Checkes, based on the SERIAL_POLL_INTERVAL_MS (defualt 300ms), 
 * if new serial input is available. If so, the buffer is read into a parameter vector
 * and handled, based on the command, values and flags contained.
 */
void Cli::processCommand()
{

    // No input -> do nothing
    if (!Serial.available() || wip)
        return;

    // Flag as no-interrupt
    wip = 1;

    // Split input into parameter vector
    std::vector<String> inputVector = {};
    while (Serial.available())
    {

        if (Serial.peek() == ' ')
        {
            Serial.read();
            continue;
        }

        auto command = Serial.readStringUntil(' ');
        command.trim();
        command.toLowerCase();

        inputVector.push_back(command);
    }

    // Determine base-command
    if (inputVector[0] == "read")
    {

        // Check if help was requested
        if (checkForHelpRequest(inputVector))
        {
            Serial.println(READ_HELP);
        }
        else
        {

            // Get values (skip base command index)
            auto readParameters = getValueNames(inputVector);

            // Check if interval is requested
            auto interval = getRequestedInterval(inputVector);

            // Check if formating is requested:
            // 0 -> NONE
            // 1 -> PLAIN
            // 2 -> JSON
            auto format = checkFormatRequest(inputVector);

            // <TODO>
            // @Joscha:
            // Schedule task, reading values and printing them to serial. 
           
            

            // </TODO>
        }
    }
    else if (inputVector[0] == "write")
    {
        // Check if help was requested
        if (checkForHelpRequest(inputVector))
        {
            Serial.println(WRITE_HELP);
        }
    }
    else if (inputVector[0] == "info")
    {
        // Check if help was requested
        if (checkForHelpRequest(inputVector))
        {
            Serial.println(INFO_HELP);
        }
    }
    else if (inputVector[0] == "config")
    {
        // Check if help was requested
        if (checkForHelpRequest(inputVector))
        {
            Serial.println(CONFIG_HELP);
        }
    }
    else if (inputVector[0] == "help")
    {
        Serial.println(COMMON_HELP);
    }
    else
    {
        Serial.println("Error: Invalid command. Use help to view the command syntax.");
    }

    // Reset ISR blocker
    wip = 0;
}

/**
 * @brief Returns value names from parameter list.
 * @param __inputVector Parameters as vector.
 * 
 * Given all input parameters, returns a new vector containing only names of values.
 * The first element is skipped, as it is the base command. 
 * All paramteters starting with "-" are considered flags and will be ignored.
 */
std::vector<String> Cli::getValueNames(std::vector<String> &inputVector)
{
    std::vector<String> parameterVector = {};

    uint8_t index = 1;
    while (!inputVector[index].startsWith("-") && index < inputVector.size())
    {
        parameterVector.push_back(inputVector[index]);
        index++;
    }

    return parameterVector;
}

/**
 * @brief Determines if help is requested.
 * @param __inputVector Parameters as vector.
 * 
 * Given all input parameters, returns true if any of the parameters is "-h" or "--help."
 */
bool Cli::checkForHelpRequest(std::vector<String> &inputVector)
{
    for (int i = inputVector.size() - 1; i >= 0; i--)
    {
        if (inputVector[i] == "-h" || inputVector[i] == "--help")
        {
            return true;
        }
    }

    return false;
}


/**
 * @brief Determines if and which output formating is requested.
 * @param __inputVector Parameters as vector.
 * 
 *  Given all input parameters as vector, returns an integer signaling the requested formating.
 *  0 -> none
 *  1 -> plain
 *  2 -> json
 */
uint8_t Cli::checkFormatRequest(std::vector<String> &inputVector)
{
    for (int i = inputVector.size() - 1; i >= 0; i--)
    {
        if (inputVector[i] == "-f" || inputVector[i] == "--format")
        {
            if (i + 1 < inputVector.size())
            {
                if (inputVector[i + 1] == "j" || inputVector[i + 1] == "json")
                {
                    return 2;
                }
                else if (inputVector[i + 1] == "p" || inputVector[i + 1] == "plain")
                {
                    return 1;
                }
            }
        }
    }

    return 0;
}

/**
 * @brief Determines the requested monitor interval.
 * @param __inputVector Parameters as vector.
 * 
 * Given all input parameters, checks if the parameters contain "-i" or "--interval".
 * If so, the next parameter is considered the requested interval in seconds and returned as result.
 * If no interval is requested, 0 is returned.
 */
uint16_t Cli::getRequestedInterval(std::vector<String> &inputVector)
{
    for (int i = inputVector.size() - 1; i >= 0; i--)
    {
        if (inputVector[i] == "-i" || inputVector[i] == "--interval")
        {
            return inputVector[i + 1].toInt();
        }
    }

    return 0;
}
