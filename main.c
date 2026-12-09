#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


// some comments are written for further refeerence during coding


int main(){
    
    // assigned group number = 1, make K constant so it doesn't change
    const int K = (1 % 7) + 1;

    // thresholds calculated from K
    float temp_critical = 80 + K;          // if temperature >= to this value, CRITICAL
    float temp_warning  = 60 + K;          // if temperature >= to this value, WARNING, if vibration is also >= 4.5, CRITICAL
    float vib_critical  = 7.1 + 0.1 * K;   // if vibration >= this, CRITICAL
    float vib_warning   = 4.5;             // WARNING if vibration >= this, same thing as temperature, if temperature is also >= to temp_warning

    // declare input/reading variables
    float temperature, vibration, latest_temp; // latest temp exists because if user inputs -1 to terminate session, then the latest temperature value becomes -1, which is an inaccurate answer for the statistics section

    // user choice, what the user picks in the menu
    int choice;

    // machine statistics and counters
    int status; // shows the status of the latest reading, 1 CRITICAL, 2 WARNING, 3 NORMAL, 0 tells the user there hasn't been a recent session
    int session_count = 0; // number of sessions since user clicks on 1
    int valid_reading_count = 0; // needed for average calculation
    int normal = 0, warning = 0, critical = 0; // for statistics, tracks how many times the machine shows normal, warning, or critical
    int consecutive_crit = 0; // how many times critical has been 
    float temp_sum; // stores total sum of valid temperatures to calculate average
    bool running; // true or false depending on if user starts new session or not
    bool shutdown = false; // used in statistics to display whether the program ended in shutdown or not

    // greeting the user, welcome screen
    printf("==============================================\n");
    printf("                    WELCOME                 \n");
    printf("   CNC SPINDLE CONDITION MONITOR (Variant M)\n");
    printf("   Group number: 1    K = %d\n", K);
    printf("==============================================\n\n");

    // big loop that loops all of the menu and loops until user types [4]
    do{
        // validate choice loop 
        do {
            // show menu
            printf("Choose an option:\n\n");
            printf("[1] Start monitoring\n[2] Show latest session\n[3] Show group thresholds\n[4] Exit\n\nChoice: "); 
            scanf("%d",&choice);
            printf("\n");

            // notifies the user of invalid choice
            if(choice<1 || choice>4) printf("Invalid option! Choose from [1] to [4].\n\n");

        } while(choice<1 || choice>4);

        

        if(choice == 1){
            // a new session is started, so set all the values to 0
            session_count++; // session count goes up by 1 after every loop until user leaves the monitoring program with -1
            normal = 0;
            warning = 0;
            critical = 0;
            valid_reading_count = 0;
            consecutive_crit = 0;
            temp_sum = 0;
            status = 0;
            running = true; // used to validate readings
            shutdown = false; // used in statistics to display whether the program ended in shutdown or not

            printf("Monitoring session #%d:\n", session_count); // displays how many times you ran the session
            printf("Enter -1 to end session.\n\n");

            while(running == true){
                // validation loop for spindle temperature
                do{
                    // prompt user for spindle temperature
                    printf("Please enter spindle temperature (C) [0 - 150], Enter [-1] to terminate session: ");
                    scanf("%f", &temperature);
                    printf("\n");
                
                    // notifies the user of invalid temperature
                    if(temperature != -1 && (temperature < 0.0 || temperature > 150.0)) printf("Invalid temperature! Enter a temperature from 0 to 150.\n\n");
                
                } while(temperature != -1 && (temperature < 0.0 || temperature > 150.0));
                
                if(temperature == -1){ //-1 acts as the sentinel value: if sentinel entered, end session normally
                    running = false;
                    printf("Session ended by user input [-1]\n\n");
                } else{ // only if the temperature input isn't [-1], the process continues here
                    // validation loop for vibration velocity 
                    do {
                        // prompt user for vibration velocity
                        printf("Please enter vibration velocity (mm/s) [0.0 - 50.0]: ");
                        scanf("%f",&vibration);
                        printf("\n");
                    
                        // notifies the user of invalid vibration velocity
                        if(vibration < 0.0 || vibration > 50.0) printf("Invalid vibration velocity! Enter a value from 0.0 to 50.0 mm/s\n\n");
                    
                    } while(vibration < 0.0 || vibration > 50.0);

                    // now that both values are validated, calculations can be made 
                    valid_reading_count++; // both values are validated so +1 for average divisor
                    temp_sum = temp_sum + temperature; // at first it was adding -1, but when moved into the else, it only adds when temperature isn't -1.
                    latest_temp = temperature;
                    printf("----> To review, current reading is %.2f \u00B0C, %.2f mm/s\n\n", temperature, vibration);
                    if(temperature >= temp_critical || vibration >= vib_critical || (temperature >= temp_warning && vibration >= vib_warning)){
                        printf("Machine Status: CRITICAL condition\n");
                        consecutive_crit++; // counter value for the 3 time thing
                        printf("Action taken: EMERGENCY STOP\n\n");
                        printf("Consecutive CRITTICAL readings: %d/3\n",consecutive_crit); // Emergency Shutdown happens at 3/3
                        status = 1; // 1 is to show "CRITICAL" when prompted to with choice = 2
                        critical++;
                        

                        // check for 3 critical readings in a row
                        if(consecutive_crit == 3){
                            shutdown = true;
                            running = false;
                            printf("3 CONSECUTIVE CRITICAL READINGS HAVE BEEN DETECTED\n");
                            printf("**EMERGENCY SHUTDOWN**\n\n");
                            printf("Session has been ended due to emergency shutdown.\n");
                        }

                    } else if(temperature >= temp_warning || vibration >= vib_warning) {
                        printf("Machine Status: WARNING condition\n");
                        printf("Action taken: spindle speed has been reduced by 20%%; inspection has been scheduled.\n\n");
                        status = 2; // 2 is to show "WARNING" when prompted to with choice = 2
                        warning++;
                        consecutive_crit = 0; // non-critical reading resets the 3 streak needed to trigger emergency shutdown

                    } else {
                        printf("The machine is in a NORMAL condition.\n\n");
                        printf("Action taken: none, continue machining\n\n");
                        status = 3;
                        normal++;
                        consecutive_crit = 0;
                    }
                }
            }
        
        } else if(choice == 2){
            if(session_count == 0){
                printf("There are no sessions yet. Choose [1] to start monitoring.\n\n");
            } else {
                printf("Statistics of the latest session:\n");
                printf("Total number of sessions: %d\n", session_count);
                printf("Number of NORMAL readings: %d\n", normal);
                printf("Number of WARNING readings: %d\n", warning);
                printf("Number of CRITICAL readings: %d\n", critical);
                if(valid_reading_count != 0){ // only find average when denominator isn't 0
                    printf("Average temperature: %.2f C\n", temp_sum/valid_reading_count);
                    float calculation_crit = critical; // the variable critical has an integer value. to calculate percentage, it must be float.
                    printf("Critical percentage: %.2f %%\n", (calculation_crit/valid_reading_count)*100);
                    printf("Most recent inputs:\nTemperature: %.2f C, %.2f mm/s\n", latest_temp,vibration);
                } else { // if denominator is 0 and invalid
                    printf("There are no valid readings yet. Please input valid reasons in your next session");
                }
                // select condition of machine 
                switch(status){
                    case 1:
                        printf("Most recent condition  : CRITICAL\n\n");
                        break;
                    
                    case 2: 
                        printf("Most recent condition  : WARNING\n\n");
                        break;
                    
                    case 3: 
                        printf("Most recent condition  : NORMAL\n\n");
                        break;

                    default:
                        printf("There are no valid readings. Please start monitoring to record your first session.\n\n");

                }
        
            }
            if(shutdown == true) printf("Latest session was ended by an EMERGENCY SHUTDOWN\n\n");

        } else if(choice == 3){
            printf("Group thresholds for Group 1 (K = %d)\n\n", K);

            // Validation Thresholds
            printf("Valid temperature: 0 to 150 C\n");
            printf("Valid vibration: 0.00 to 50.00 mm/s\n\n");

            // CRITICAL Thresholds
            printf("CRITICAL THRESHOLDS - MACHINE IS CRITICAL if: temperature >= %.2f C\n", temp_critical);
            printf("    OR vibration >= %.2f mm/s\n", vib_critical);
            printf("    OR (temperature >= %.2f C AND vibration >= %.2f mm/s)\n", temp_warning, vib_warning);
            printf("    Action: EMERGENCY STOP\n\n");
            // WARNING Thresholds
            printf("WARNING if: temperature >= %.2f C\n", temp_warning);
            printf("    OR vibration >= %.2f mm/s\n", vib_warning);
            printf("    Action: Reduce speed by 20%%; schedule inspection\n\n");   
            // NORMAL Thresholds
            printf("NORMAL: if otherwise, and readings do not match the above\n");
            printf("    Action: none, continue\n\n");

            printf("3 consecutive CRITICAL readings = EMERGENCY SHUTDOWN.\n\n");

        } else if(choice == 4){
            printf("Monitoring Program stopped.\n\n");
        }
    } while(choice != 4); 
    return 0;
}
