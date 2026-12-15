#pragma once

#include <cmath>
#include <memory>
#include <utility>

#include "stop.hpp"

struct Track {
  Track(std::shared_ptr<Stop> other_stop, double distance)
    : other_stop_(std::move(other_stop)), distance_(distance) {}

  [[nodiscard]] auto get_other_stop() const -> std::shared_ptr<Stop> { return this->other_stop_; }

  [[nodiscard]] auto get_distance() const -> double { return this->distance_; }

  /// Calculate the cost to go to the other stop, rounded to cents.
  [[nodiscard]] auto get_cost_from(const std::shared_ptr<const Stop> &current_stop) const
    -> double {
    double total_cost{0.0};
    // Regular cost to take this section of track
    total_cost +=
      std::round(this->distance_ * this->other_stop_->get_line()->cost_per_mile * 100) / 100;
    // Additional cost to begin a new trip or transfer to a different line
    if (
      current_stop->get_path_cost() == 0.0
      || this->other_stop_->get_line() != current_stop->get_line()
    ) {
      total_cost += this->other_stop_->get_line()->base_cost;
    }
    return total_cost;
  }

private:
  std::shared_ptr<Stop> other_stop_;
  double                distance_; ///< The distance to the other stop (in miles).
};
