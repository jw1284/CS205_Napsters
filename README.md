# Welcome to Napsters!
Napsters is the ultimate nap spot reservation system. It is a GTK-based desktop application 
that ultimately allows you to connect yourself and your pets to the comfiest nap spots in the world. This system provides a GUI built 
using the GTKmm library and C++. It consists of several components including the backend logic, 
UI elements, and database configuration. 

To run our program, we recommend opening the program in an IDE like CLion and building and running the program.

To run our tests, please ensure you copy the [googletest](https://github.com/google/googletest) directory into the repository first.

To generate the documentation, simply run
`doxygen Doxyfile`
in the command line.

#### Prerequisites:
Before building the system, make sure you have the following things installed, it is critical 
for the build to work. 
- a GTKmm library 
- C++ compiler
- SQLite3

#### Building the System:
- clone the Napsters repository to your local machine using GIT.
- Direct yourself to the directory where you cloned the repository.
- Drop the tables, using the following steps, to ensure a smooth execution.
    - Change your directory to the database folder by typing `cd database` in the terminal, then pressing enter.
    - Type `make drop` and press enter.
    - Type `make build` and press enter.
- Use your C++ compiler, we used CLion, to compile the source files. Make sure to link against 
the GTK library. 
- Execute the compiled executable to launch the Napsters app

#### Usage: 
Simply Log In or Create an Account and then Load the Napping Spots!

*Indoor* Napping Spots have a *house* icon.  
*Outdoor* napping spots have a *tree* icon.

Click **"Reserve"** to view a calendar of available dates and times for the napping spot of your dreams!

After your nap, you can click **"My Reservations"** to leave a rating and review of the napping spot.

When you are finished, click **"Settings"** to Log Out!   

#### Components:
Here are the main components that the Napsters system consists of:
- Backend: constains classes such as "NappingSPot" , "Account" , "Model" , "Reservation" , 
"Review." These classes handle specific functionalities such as managing nap spots, user 
accounts, reviews, and reservations. 
- UI: Provides the graphical UI using the GTKmm library. It includes classes such as 
"HomePage" , "MainApplication" , "NapSpotBlock" , "ReservationBlock" , "UploadReviewPage."

#### Authors:
This project was completed by Gia Mazza, Jasmina Frederico, Imaan Ali, and Jasmine Williams.
