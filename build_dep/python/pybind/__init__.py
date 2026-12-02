import importlib
_mod = importlib.import_module('agibot_gdk.agibot_gdk')   # 导入同目录的 .so
globals().update({k: getattr(_mod, k) for k in dir(_mod) if not k.startswith('_')})
# 把子模块挂进来
from . import dds