#ifndef CELL_H
#define CELL_H

#include <cstddef>
#include <memory>
#include <vector>

#include "cellType.h"
#include "../statuses/status.h"

class Cell {
    public: 
        Cell(CellType type);
        CellType GetType() const;
        bool IsPassable() const;
        int GetMovementCost() const;

        void AddStatus(const Status& status);
		bool HasStatuses() const;
		std::size_t GetStatusCount() const;
		const std::vector<std::shared_ptr<const Status>>& GetStatuses() const;
		std::vector<std::size_t> ApplyStatusesTo(Robot& robot) const;
		void RemoveStatusAt(std::size_t index);
        
    private:
        CellType type_;
        std::vector<std::shared_ptr<const Status>> statuses_;
};

#endif