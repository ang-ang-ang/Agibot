#pragma once

#include <array>
#include <memory>
#include <string>
#include <vector>

#include "common/types.h"

namespace agibot {
namespace gdk {

// Adapter-level lightweight facade for core Junsheng features
class ExperimentalAPI {
 public:
  ExperimentalAPI();
  ~ExperimentalAPI();

  // Object list publishers
  GDKRes PublishObjectList(const std::vector<std::vector<double>>& predn,
                           const std::vector<const double*>& T_list_4x4,
                           const std::array<double, 3>& obb_extents,
                           int camera_id, const std::string& frame_id,
                           double timestamp_sec, int kpt_num,
                           bool include_keypoints);

  GDKRes PublishObjectListFromPoses(
      const std::vector<const double*>& T_list_4x4,
      const std::vector<double>& pose_conf,
      const std::array<double, 3>& obb_extents, int camera_id,
      const std::string& frame_id, double timestamp_sec);

  // Taskflow topics
  GDKRes PublishSkillResponse(const SkillResponse& resp);
  GDKRes PublishSkillState(const SkillState& state);
  bool GetLastSkillRequest(const std::string& skill_name, SkillRequest& out);

 private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

}  // namespace gdk
}  // namespace agibot


