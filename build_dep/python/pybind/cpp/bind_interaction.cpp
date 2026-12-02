#include <pybind11/pybind11.h>

#include <any>

#include "gdk/gdk.h"

namespace py = pybind11;

void bind_interaction(py::module& m) {
  py::class_<agibot::gdk::Interaction>(m, "Interaction")
      .def(py::init<>())
      .def("set_language",
           [](agibot::gdk::Interaction& self, agibot::gdk::Language language) {
             auto res = self.SetLanguage(language);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("SetLanguage failed");
             }
           })
      .def("set_call_mode",
           [](agibot::gdk::Interaction& self, bool is_on) {
             auto res = self.SetCallMode(is_on);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("SetCallMode failed");
             }
           })
      .def("set_volume",
           [](agibot::gdk::Interaction& self, int32_t volume) {
             auto res = self.SetVolume(volume);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("SetVolume failed");
             }
           })
      .def("set_wakeup_switch",
           [](agibot::gdk::Interaction& self, bool is_on) {
             auto res = self.SetWakeupSwitch(is_on);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("SetWakeupSwitch failed");
             }
           })
      .def("set_audio_switch",
           [](agibot::gdk::Interaction& self, bool is_on) {
             auto res = self.SetAudioSwitch(is_on);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("SetAudioSwitch failed");
             }
           })
      .def("set_display_switch",
           [](agibot::gdk::Interaction& self, bool is_on) {
             auto res = self.SetDisplaySwitch(is_on);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("SetDisplaySwitch failed");
             }
           })
      .def("play_tts",
           [](agibot::gdk::Interaction& self, const std::string& text) {
             auto res = self.PlayTts(text);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("PlayTts failed");
             }
           })
      .def("play_audio",
           [](agibot::gdk::Interaction& self, const std::string& audio_path) {
             auto res = self.PlayAudio(audio_path);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("PlayAudio failed");
             }
           })
      .def("play_video",
           [](agibot::gdk::Interaction& self, const std::string& video_path,
              int32_t loop_count) {
             auto res = self.PlayVideo(video_path, loop_count);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("PlayVideo failed");
             }
           })
      .def("get_func_status",
           [](agibot::gdk::Interaction& self) {
             agibot::gdk::VoiceFuncStatus func_status;
             auto res = self.GetFuncStatus(func_status);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("GetFuncStatus failed");
             }
             return func_status;
           })
      .def("get_asr_text",
           [](agibot::gdk::Interaction& self) {
             std::string asr_text;
             auto res = self.GetAsrText(asr_text);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("GetAsrText failed");
             }
             return asr_text;
           })
      .def("register_callback",
           [](agibot::gdk::Interaction& self, const std::string& type,
              py::function func) {
             if (type == "get_asr_text") {
               auto callback = [func, type](const std::any& data) {
                 try {
                   py::gil_scoped_acquire gil;
                   const std::string& str =
                       std::any_cast<const std::string&>(data);
                   func(py::str(str));
                 } catch (const std::bad_any_cast& e) {
                   throw std::runtime_error(
                       "Type mismatch in callback for type '" + type +
                       "': " + std::string(e.what()));
                 } catch (const std::exception& e) {
                   throw std::runtime_error("RegisterCallback failed: " +
                                            std::string(e.what()));
                 }
               };
               auto res = self.RegisterCallback(type, callback);
               if (res != agibot::gdk::GDKRes::kSuccess) {
                 throw std::runtime_error("RegisterCallback failed");
               }
             } else {
               throw std::runtime_error("Unsupported callback type: '" + type +
                                        "'");
             }
           })
      .def("unregister_callback",
           [](agibot::gdk::Interaction& self, const std::string& type) {
             auto res = self.UnregisterCallback(type);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("UnregisterCallback failed");
             }
           });
}