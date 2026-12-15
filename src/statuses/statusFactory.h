#ifndef STATUS_FACTORY_H
#define STATUS_FACTORY_H

#include <memory>

#include "status.h"
#include "statusType.h"

class StatusFactory {
	public:
		std::unique_ptr<Status> Create(StatusType type) const;
};

#endif