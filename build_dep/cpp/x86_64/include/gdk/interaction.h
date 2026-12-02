#pragma once

#include <any>
#include <functional>
#include <string>

#include "common/types.h"

namespace agibot {
namespace gdk {

class InteractionImpl;

class Interaction {
 public:
  Interaction();
  ~Interaction();

  GDKRes SetLanguage(const Language& language);
  GDKRes SetCallMode(const bool& is_on);
  GDKRes SetVolume(const int32_t& volume);
  GDKRes SetWakeupSwitch(const bool& is_on);
  GDKRes SetAudioSwitch(const bool& is_on);
  GDKRes SetDisplaySwitch(const bool& is_on);
  GDKRes PlayTts(const std::string& text);
  GDKRes PlayAudio(const std::string& audio_path);
  GDKRes PlayVideo(const std::string& video_path, const int32_t& loop_count);
  GDKRes GetFuncStatus(VoiceFuncStatus& func_status);
  GDKRes GetAsrText(std::string& asr_text);

  GDKRes RegisterCallback(const std::string& type,
                          std::function<void(const std::any&)> callback);

  GDKRes UnregisterCallback(const std::string& type);

 private:
  GDKRes Init();

  std::unique_ptr<InteractionImpl> impl_;
};

}  // namespace gdk
}  // namespace agibot