#pragma once

#include <memory>

#include "common/types.h"

namespace agibot {
namespace gdk {

class BundleDataImpl;  // forward declaration of pimpl

/// @class Bundle
/// @brief 提供 bundle_data 的对外接口
class Bundle {
 public:
  Bundle();
  ~Bundle();

  /// @brief 获取最新的 bundle 数据
  /// @param timeout_ms 超时时间（毫秒），预留参数（当前未使用）
  /// @param bundle 输出参数，最新的 bundle 数据
  /// @return GDKRes 结果码
  GDKRes GetLatestBundle(const float timeout_ms, std::shared_ptr<BundleData>& bundle);

  /// @brief 按时间戳获取最近的 bundle 数据
  /// @param timestamp_ns 目标时间戳（纳秒）
  /// @param timeout_ms 超时时间（毫秒），预留参数（当前未使用）
  /// @param bundle 输出参数，最近的 bundle 数据
  /// @return GDKRes 结果码
  GDKRes GetNearestBundle(const uint64_t timestamp_ns, const float timeout_ms,
                          std::shared_ptr<BundleData>& bundle);

  /// @brief 关闭 bundle dds 订阅
  /// @return GDKRes 结果码
  GDKRes Close();

 private:
  GDKRes Init();
  std::unique_ptr<BundleDataImpl> impl_;
};

}  // namespace gdk
}  // namespace agibot


