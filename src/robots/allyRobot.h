#ifndef ALLY_ROBOT_H
#define ALLY_ROBOT_H

#include "robot.h"

class AllyRobot : public Robot {
	public:
		AllyRobot();

		void OnInteractedBy(Robot& initiator) override;

	private:
		int healAmount_;
};

#endif