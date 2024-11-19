#include "main.h"
#include "config.h"
#include "drive.h"
#include "lemlib/chassis/chassis.hpp"
#include "lemlib/logger/logger.hpp"
#include "lemlib/util.hpp"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "pros/motors.h"
#include "pros/optical.h"
#include "pros/rtos.hpp"
#include "selector.h"

#if PROS_VERSION_MAJOR >= 4
 #define PROS4
        
/* Compat layer - missing functions */
            
extern "C" {
        
typedef void* V5_DeviceT; // opaque pointer
V5_DeviceT vexDeviceGetByIndex(int index);
double vexDeviceOpticalIntegrationTimeGet(V5_DeviceT dev);
void vexDeviceOpticalIntegrationTimeSet(V5_DeviceT dev, double time);

namespace pros { namespace c {
  double optical_get_integration_time(uint8_t port) {
    V5_DeviceT dev = vexDeviceGetByIndex(port-1);
    return vexDeviceOpticalIntegrationTimeGet(dev);
  }
        
  void optical_set_integration_time(uint8_t port, double time) {
    V5_DeviceT dev = vexDeviceGetByIndex(port-1);
    vexDeviceOpticalIntegrationTimeSet(dev, time);
  }
} }
            
}
#endif

Stopwatch stopwatch { "general" };

double metersToInches(double m) {
	return m * 39.3701;
}

double inchesToMeters(double in) {
	return in / 39.3701;
}

double average(double num1, double num2) {
	return (num1 + num2) / 2.0;
}

void resetUsingGPS() {
	// bool leftGPSValid = leftGPS.get_error() < 0.011;
	// bool rightGPSValid = rightGPS.get_error() < 0.011;

	// if (leftGPSValid && !rightGPSValid) {
	// 	pros::gps_position_s_t leftGPSData = leftGPS.get_position();
	// 	chassis.setPose(metersToInches(leftGPSData.x), metersToInches(leftGPSData.y), inertial.get_heading());
	// }

	// if (rightGPSValid && !leftGPSValid) {
	// 	pros::gps_position_s_t rightGPSData = rightGPS.get_position();
	// 	chassis.setPose(metersToInches(rightGPSData.x), metersToInches(rightGPSData.y), inertial.get_heading());
	// }

	// if (leftGPSValid && rightGPSValid) {
	// 	pros::gps_position_s_t leftGPSData = leftGPS.get_position();
	// 	pros::gps_position_s_t rightGPSData = rightGPS.get_position();
	// 	chassis.setPose(metersToInches(average(leftGPSData.x, rightGPSData.x)), metersToInches(average(leftGPSData.y, rightGPSData.y)), inertial.get_heading());
	// }
}

// bool isTracking = false;
// double sumOfDistance = 0;
// double oldX = 0, oldY = 0;
// void distanceTrack() {
// 	while (true) {
// 		if (isTracking) {
// 			lemlib::Pose pose = chassis.getPose();
// 			double x = pose.x;
// 			double y = pose.y;

// 			sumOfDistance += sqrt(pow((x - oldX), 2) + pow((y - oldY), 2));

// 			oldX = x;
// 			oldY = y;
// 		}

// 		pros::delay(20);
// 	}
// }

int auto_arm_state = 0;
bool auto_arm_on = true;
void auto_arm() {
	while (true) {
		while (auto_arm_on) {
			double arm_pos = armEncoder.get_position()/100.0;

			if (auto_arm_state == 0) {
				if (arm_pos > 10) {
					arm.move(-127);
				} else {
					arm.move(0);
				}
			}

			else if (auto_arm_state == 1) {
				double diff = arm_pos - 21;
				double speed = -((diff/30.0)*127);

				if (arm_pos > 22) {
					arm.move(speed);
				} else if (arm_pos < 20) {
					arm.move(speed);
				} else {
					arm.move(0);
				}
			}

			else if (auto_arm_state == 2) {
				double diff = arm_pos - 149;
				double speed = -((diff/30.0)*127);

				if (arm_pos > 151) {
					arm.move(speed);
				} else if (arm_pos < 147) {
					arm.move(speed);
				} else {
					arm.move(0);
				}
			}

			else if (auto_arm_state == 3) {
				double diff = arm_pos - 240;
				double speed = -((diff/30.0)*127);

				if (arm_pos > 242) {
					arm.move(speed);
				} else if (arm_pos < 238) {
					arm.move(speed);
				} else {
					arm.move(0);
				}
			}

			else {
				double diff = arm_pos - 100;
				double speed = -((diff/30.0)*127);

				if (arm_pos > 102) {
					arm.move(speed);
				} else if (arm_pos < 98) {
					arm.move(speed);
				} else {
					arm.move(0);
				}
			}

			pros::delay(10);
		}

		pros::delay(20);
	}
}

enum RingColor {
	RED,
	BLUE,
	NONE
};

RingColor get_current_color() {
	double hue = optical.get_hue();
	double saturation = optical.get_saturation();

	RingColor current_color = NONE;
	if ((hue > 340 || hue < 10) && saturation > 0.35) {
		current_color = RED;
	} else if ((hue > 170 && hue < 220) && saturation > 0.35) {
		current_color = BLUE;
	}

	// printf("%lf, %lf, %d, %d\n", hue, saturation, current_color, optical.get_proximity());

	return current_color;
}

bool color_sort_on = true;
bool stop_intake_when_ring_detected = false;
int color_sort() {
	while (true) {
		while (color_sort_on) {
			RingColor current_color = get_current_color();

			// printf("Ring Type %d : hue %lf saturation %lf\n", current_color, hue, saturation);
			// printf("%d\n", optical.get_proximity());

			if (current_color == color || current_color == NONE || optical.get_proximity() < 45) {
				if (stop_intake_when_ring_detected && current_color == color && optical.get_proximity() > 45) {
					intake.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
					intake.move(0);
				} else if (intakeDirection == 1) {
					intake.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
					intake.move(127);
				} else if (intakeDirection == -1) {
					intake.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
					intake.move(-127);
				} else {
					intake.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
					intake.move(0);
				}
			} else {
				intake.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);

				// printf("Sensed ring type %d\n", current_color);
				int iterator = 0;
				while (intakeDirection == 1 && current_color != NONE && iterator < 6) {
					intake.move(127);
					current_color = get_current_color();
					iterator++;
					// printf("%d, %d\n", current_color, iterator);
					pros::delay(10);
				}

				// printf("Ring type %d is above optical sensor\n", current_color);
				iterator = 0;
				while (intakeDirection == 1 && iterator < 0) {
					intake.move(127);
					pros::delay(10);
					iterator++;
				}

				// printf("Stopping intake\n");
				iterator = 0;
				intake.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
				while (intakeDirection == 1 && iterator < 30) {
					intake.move(0);
					pros::delay(10);
					iterator++;
				}
				intake.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);

				// printf("Pausing color sort\n");
				iterator = 0;
				while (intakeDirection == 1 && iterator < 10) {
					intake.move(127);
					pros::delay(10);
					iterator++;
				}

				// printf("Back to normal\n");
			}

			pros::delay(10);
		}

		while (!color_sort_on) {
			if (intakeDirection == 1) {
				intake.move(127);
			} else if (intakeDirection == -1) {
				intake.move(-127);
			} else {
				intake.move(0);
			}

			pros::delay(10);
		}

		pros::delay(10);
	}
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	lvgl_screen_init(); // initialize lvgl screen

	printf("Program start.\n");

	// if (autonType == 0) toggle_intake_riser();
	pros::c::optical_set_integration_time(optical.get_port(), 10);

	chassis.calibrate(); // calibrate sensors

	inertial.set_data_rate(5);
	verticalEncoder.set_data_rate(5);
	horizontalEncoder.set_data_rate(5);
	armEncoder.set_data_rate(5);
	
	armEncoder.set_position(0);
	arm.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

	optical.set_led_pwm(100);

	// pros::Task screen_task([&]() {
	// 	char text[100];
	// 	while (true) {
	// 		lemlib::Pose odomPos = chassis.getPose();

	// 		sprintf(text, "(%.2lf, %.2lf, %.2lf)\nArm: %.0lf | Intake: %.0lf | Left Drive: %.0lf, %.0lf, %.0lf | Right Drive: %.0lf, %.0lf, %.0lf", odomPos.x, odomPos.y, odomPos.theta, arm.get_temperature(), intake.get_temperature(), leftMotorB.get_temperature(), leftMotorM.get_temperature(), leftMotorF.get_temperature(), rightMotorB.get_temperature(), rightMotorM.get_temperature(), rightMotorF.get_temperature());
	// 		lv_label_set_text(stats_label, text);

	// 		pros::delay(1000);
	// 	}
	// });
	
	// pros::Task distance_track(distanceTrack);
	pros::Task arm_task(auto_arm);
	pros::Task intake_task(color_sort);

	// lemlib::infoSink()->setLowestLevel(lemlib::Level::DEBUG);
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
	// chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
	// chassis.setPose(0, 0, 0);
	// turnToHeading(90, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// pros::delay(1000);
	// turnToHeading(270, {.direction = AngularDirection::CW_CLOCKWISE, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// pros::delay(1000);
	// turnToHeading(0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// // moveToPoint(0, 24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1.5});
	// pros::delay(100000);

	stopwatch.reset();
	// printf("Autonomous started.\n");

	// autonTest();

	// printf("Temperatures: A%.0lf I%.0lf L%.0lf,%.0lf,%.0lf R%.0lf,%.0lf,%.0lf\n",
	// 				arm.get_temperature(), intake.get_temperature(),
	// 				leftMotorB.get_temperature(), leftMotorM.get_temperature(), leftMotorF.get_temperature(),
	// 				rightMotorB.get_temperature(), rightMotorM.get_temperature(), rightMotorF.get_temperature());
	// printf("Battery Level: %.0lf%%\n", pros::battery::get_capacity());

	// if (matchType != 2) {
	// 	printf("Autonomous Type: %s %s %s\n", ((color == 0) ? "Red" : "Blue"),
	// 																				((autonType == 0) ? "AWP" : ((autonType == 1) ? "Negative" : "Positive")),
	// 																				((matchType == 0) ? "Quals" : "Elims"));
	// } else {
	// 	printf("Autonomous Type: Skills\n");
	// }

	// chassis.setPose({ 0, 0, 0 });
	// moveToPoint(0, 24, {.forwards = true, .maxSpeed = 120, .minSpeed = 10, .earlyExitRange = 1});
	// turnToHeading(90, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// moveToPoint(24, 24, {.forwards = true, .maxSpeed = 120, .minSpeed = 10, .earlyExitRange = 1});
	// turnToHeading(180, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// return;

	// chassis.setPose({ 0, 0, 0});
	// pros::Task([&]{
	// 	while (true) {
	// 		if (chassis.isInMotion()) {
	// 			printf("MOTION STARTED\n");
	// 			int i = 0;
	// 			while (chassis.isInMotion()) {
	// 				std::vector<double> left = leftMotorGroup.get_actual_velocity_all();
	// 				double avgLeft = (left.at(0) + left.at(1) + left.at(2)) / 3;

	// 				std::vector<double> right = rightMotorGroup.get_actual_velocity_all();
	// 				double avgRight = (right.at(0) + right.at(1) + right.at(2)) / 3;

	// 				printf("%d,%lf,%lf,%lf,%lf,%lf\n", i*20, chassis.getPose().x, chassis.getPose().y, chassis.getPose().theta, avgLeft, avgRight);
	// 				pros::delay(20);
	// 				i++;
	// 			}
	// 			printf("MOTION ENDED");
	// 		}

	// 		pros::delay(10);
	// 	}
	// });
	
	// moveToPoint(0, 72, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	// leftMotorGroup.move(0);
	// rightMotorGroup.move(0);

	// return;

	toggle_odom_lift(false);
	color_sort_on = true;
	stop_intake_when_ring_detected = false;

	// autonTest();

	// return;
	
	if (matchType == 2) {
		skills();
	}

	else if (autonType == 0) {
		soloAutonWinPoint();
	} else if (autonType == 1 && riskLevel == 0) {
		auton1Safe();
	} else if (autonType == 1 && riskLevel == 1) {
		auton1();
	} else if (autonType == 2 && riskLevel == 0) {
		auton2Safe();
	} else if (autonType == 2 && riskLevel == 1) {
		auton2();
	}

	printf("Autonomous Duration: %.3lf seconds.\n", (stopwatch.get() / 1000.0));
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {
	// 	double hue = optical.get_hue();
	// 	double saturation = optical.get_saturation();
	// 	if ((hue > 340 || hue < 10) &&
	// 			saturation > 0.35) {
	// 		printf("RED RING!!! %lf %lf\n", hue, saturation);
	// 	}
	// 	if ((hue > 200 && hue < 220) &&
	// 			saturation > 0.35) {
	// 		printf("BLUE RING!!! %lf %lf\n", hue, saturation);
	// 	} 
	// 	pros::delay(200);

	// printf("%lf, %lf, %lf, %lf\n", optical.get_rgb().red, optical.get_rgb().green, optical.get_rgb().blue, optical.get_rgb().brightness);
	// pros::delay(500);

	// printf("%lf, %lf, %lf\n", optical.get_hue(), optical.get_saturation(), optical.get_brightness());
	// pros::delay(500);

	// autonomous();

	toggle_odom_lift(false);
	color_sort_on = false;
	stop_intake_when_ring_detected = false;

	while (true) {
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
			intakeDirection = 1;
		} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
			intakeDirection = -1;
		} else {
			intakeDirection = 0;
		}

		if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)) {
			toggle_clamp();
		}

		if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) {
			toggle_doinker();
		}

		if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_X)) {
			auto_arm_on = true;

			if (auto_arm_state == 1) {
				intakeDirection = -1;
				pros::delay(40);
				intakeDirection = 0;
			}

			auto_arm_state = std::min(auto_arm_state+1, 2);
		}
		
		if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)) {
			auto_arm_on = true;
			
			auto_arm_state = std::max(auto_arm_state-1, 0);
		}

		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
			auto_arm_on = false;
			arm.move(127);
		} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
			auto_arm_on = false;
			arm.move(-127);
		} else {
			if (!auto_arm_on) {
				arm.move(0);
			}
		}

		if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) {
			auto_arm_on = true;

			if (auto_arm_state < 2) {
				toggle_odom_lift(true);

				intakeDirection = -1;
				pros::delay(40);
				intakeDirection = 0;
			}

			auto_arm_state = 2;
		}

		// if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP)) {
		// 	lemlib::Pose pose = chassis.getPose();
		// 	double x = pose.x;
		// 	double y = pose.y;
		// 	double theta = pose.theta;

		// 	if (isTracking) {
		// 		double error = sqrt(pow(x, 2) + pow(y, 2));
		// 		printf("%lf,(%lf %lf %lf),%lf\n", sumOfDistance, x, y, theta, error);
		// 	}

		// 	isTracking = !isTracking;
		// 	chassis.setPose(0, 0, 0);
		// 	sumOfDistance = 0;
		// 	oldX = 0;
		// 	oldY = 0;
		// }

		int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
		int leftX = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_X);

		chassis.arcade(leftY, leftX);

		pros::delay(25);
	}
}
