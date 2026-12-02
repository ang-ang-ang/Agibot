#pragma once

#include <cstdint>
#include <cstring>
#include <functional>
#include <memory>
#include <vector>

namespace agibot {
namespace gdk {

/// @class DataView
/// @brief data view
/// @details data view related function
class DataView {
 public:
  /// @enum OwnershipType
  /// @brief ownership type
  /// @details ownership type related information
  enum class OwnershipType { OWNED, BORROWED };

  DataView() = default;

  DataView(const void* data, size_t size);

  explicit DataView(const std::vector<uint8_t>& vec);

  DataView(const DataView& other);

  DataView& operator=(const DataView& other);
  DataView(DataView&& other) noexcept;
  DataView& operator=(DataView&& other) noexcept;

  /// @brief data
  /// @details use to get the data of the data view
  /// @return the data of the data view
  const uint8_t* data() const { return data_; }

  /// @brief mutable_data
  /// @details use to get the mutable data of the data view
  /// @return the mutable data of the data view
  uint8_t* mutable_data() { return const_cast<uint8_t*>(data_); }

  /// @brief size
  /// @details use to get the size of the data view
  /// @return the size of the data view
  size_t size() const { return size_; }

  /// @brief IsOwned
  /// @details use to check if the data view is owned
  /// @return true if the data view is owned, false otherwise
  bool IsOwned() const { return ownership_ == OwnershipType::OWNED; }

  /// @brief Clone
  /// @details use to clone the data view
  /// @return the cloned data view
  DataView Clone() const;

  /// @brief CreateOwnedFrom
  /// @details use to create a data view from owned data
  /// @param data the data of the data view, input parameter
  /// @param size the size of the data view, input parameter
  /// @return the created data view
  static DataView CreateOwnedFrom(const void* data, size_t size);

  /// @brief AssignOwnedData
  /// @details use to assign owned data to the data view
  /// @param data the data of the data view, input parameter
  /// @param size the size of the data view, input parameter
  void AssignOwnedData(const void* data, size_t size);

 private:
  const uint8_t* data_ = nullptr;
  size_t size_ = 0;
  OwnershipType ownership_ = OwnershipType::BORROWED;
  std::vector<uint8_t> owned_buffer_;
};
}  // namespace gdk
}  // namespace agibot