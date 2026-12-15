#pragma once

#include <cmath>
#include <limits>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

struct Line {
  std::string name;
  double      base_cost{0.0};
  double      cost_per_mile{0.0};
};

struct Stop {
  // NOLINTBEGIN(misc-non-private-member-variables-in-classes,
  // cppcoreguidelines-non-private-member-variables-in-classes)

  std::string station_name;                            ///< The name of the station this stop is at.
  std::unordered_set<std::shared_ptr<Stop>> transfers; ///< Other lines' stops at the same station.
  std::shared_ptr<Stop> path_predecessor;              ///< The predecessor stop in path algorithms.
  double                path_distance{PATH_INFINITY};  ///< The distance value in path algorithms.

  // NOLINTEND(misc-non-private-member-variables-in-classes,
  // cppcoreguidelines-non-private-member-variables-in-classes)

  Stop(std::string id, std::shared_ptr<const Line> line)
    : id_(std::move(id)), line_(std::move(line)) {}

  /// Retrieve the ID of this stop.
  [[nodiscard]] auto get_id() const -> std::string_view { return std::string_view{this->id_}; }

  /// Retrieve the line of this stop.
  [[nodiscard]] auto get_line() const -> std::shared_ptr<const Line> { return this->line_; }

  /// Set the cost for shortest path algorithms. Automatically rounds to cents.
  void set_path_cost(const double cost) { this->path_cost_ = std::round(cost * 100) / 100; }

  /// Get the cost for shortest path algorithms. Always rounded to cents.
  [[nodiscard]] auto get_path_cost() const -> double { return this->path_cost_; }

  /// Reset the predecessor, distance, and cost for restarting shortest path algorithms.
  void path_reset() {
    this->path_predecessor = nullptr;
    this->path_distance    = PATH_INFINITY;
    this->path_cost_       = PATH_INFINITY;
  }

private:
  /// Allows access to internals in `TEST(TestTrack, GetCost)`, specifically to set the stop's line
  /// (class name matches GoogleTest's naming).
  friend class TestTrack_GetCost_Test;

  /// A reasonably large value to be used as "infinity" in shortest path algorithms.
  static constexpr double PATH_INFINITY{std::numeric_limits<double>::max() / 2};

  std::string                 id_;
  std::shared_ptr<const Line> line_; ///< The line this stop belongs to.
  double                      path_cost_{PATH_INFINITY};
};

/// Type alias for managing multiple transfer stops.
using Station = std::unordered_set<std::shared_ptr<Stop>>;

/// Struct for managing a pair of start and destination stations.
struct StationPair {
  Station start, dest;
};

/// Type alias for readability in shortest path algorithms.
using Route = std::vector<std::shared_ptr<Stop>>;
