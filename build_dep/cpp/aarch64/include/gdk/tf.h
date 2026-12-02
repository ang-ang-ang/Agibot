#pragma once

#include "common/types.h"

namespace agibot {
namespace gdk {

class TFImpl;

class TF {
 public:
  TF();
  ~TF();

  GDKRes GetAllTfFromBaseLink(std::vector<TransformStamped>& transforms);

  GDKRes GetTfFromBaseLink(const std::string& child_frame_id,
                           Transform& transform);

  GDKRes GetTfFromSensor(const SensorExtrinsicType& sensor_extrinsic_type,
                         Transform& transform);

  GDKRes LookupTransformLatest(const std::string& target_frame,
                               const std::string& source_frame,
                               Transform& transform,
                               uint64_t* timestamp_ns = nullptr);

  GDKRes LookupTransform(const std::string& target_frame,
                         const std::string& source_frame, uint64_t time_ns,
                         Transform& transform);

  bool CanTransform(const std::string& target_frame,
                    const std::string& source_frame);

  std::vector<std::string> GetAllFrameNames();

  GDKRes GetLatestTimestamp(const std::string& frame_id,
                            uint64_t& timestamp_ns);

  void Clear();

 private:
  GDKRes Init();

  std::unique_ptr<TFImpl> tf_impl_;
};

}  // namespace gdk
}  // namespace agibot