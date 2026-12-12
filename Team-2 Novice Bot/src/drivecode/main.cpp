#include "main.h"
#include "pros/misc.h"
#include "drivecode/objects.hpp"
#include "pros/rtos.hpp"
#include <cstdint>

void on_center_button() {
	static bool pressed = false;
	pressed = !pressed;
	if (pressed) {
		pros::lcd::set_text(2, "I was pressed!");
	} else {
		pros::lcd::clear_line(2);
	}
}

void initialize() {
	pros::lcd::initialize();
	pros::lcd::set_text(1, "Hello PROS User!");

	pros::lcd::register_btn1_cb(on_center_button);
}


void disabled() {}


void competition_initialize() {}


void autonomous() {}

//lift code 
void updatelift() { 
	if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) { 
		lift.move(127);
	}
	else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) { 
		lift.move(-127);
	}
	else {lift.move(0);}
}
//intake code
void updateintake(){
	if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
		intake.move(127);
	}
	else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
		intake.move(-127);
	}
	else{
		intake.move(0);
	}
	
}
//end of intake code

void opcontrol(
	
) { 

	while (true) { 
	

		//arcade drive controls
		int throttle = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
		//throttle is stick going up for pos value and down for neg value
		int direction = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
		
	

		/*toggle for different drive train modes
		this one will just be a test to see if the drive modes work
		so it will just stop all motors*/
		int left = throttle + direction;
		int right = throttle - direction;
		
		
		leftmotors.move(left);
		rightmotors.move(right);
		pros::delay (10);
		//lift code called
		updatelift();
		//intake code called
		updateintake();
	}
}




