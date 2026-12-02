#!/usr/bin/env python3
"""
完全独立的Agibot GDK Python包setup.py
不依赖外部构建系统，所有依赖通过pip安装
"""

import os
import sys
import platform
import subprocess
from pathlib import Path
import shutil

# 在导入pybind11之前，先安装requirements.txt中的依赖
def install_requirements():
    """安装requirements.txt中的依赖"""
    requirements_file = Path(__file__).parent / "requirements.txt"
    if requirements_file.exists():
        print("正在安装构建依赖...")
        try:
            # 读取requirements.txt
            with open(requirements_file, 'r') as f:
                requirements = []
                for line in f:
                    line = line.strip()
                    # 跳过注释和空行
                    if line and not line.startswith('#') and not line.startswith('sudo'):
                        requirements.append(line)
            
            # 安装每个依赖
            for req in requirements:
                print(f"安装依赖: {req}")
                result = subprocess.run([
                    sys.executable, "-m", "pip", "install", req
                ], capture_output=True, text=True)
                if result.returncode != 0:
                    print(f"警告: 安装 {req} 失败: {result.stderr}")
                else:
                    print(f"成功安装: {req}")
        except Exception as e:
            print(f"安装依赖时出错: {e}")

# 安装依赖
install_requirements()

# 现在可以安全地导入pybind11
from setuptools import setup
from setuptools.command.install import install
from pybind11.setup_helpers import Pybind11Extension, build_ext
from pybind11 import get_cmake_dir
import pybind11

# 获取项目根目录
PROJECT_ROOT = Path(__file__).parent.parent.parent.parent
ADAPTER_ROOT = Path(__file__).parent.parent
PYBIND_ROOT = Path(__file__).parent

BUILD_DDS_ONLY = os.environ.get('BUILD_DDS_ONLY', 'false').lower() == 'true'

target_arch = os.environ.get("TARGET_ARCH")
if not target_arch:
    target_arch = platform.machine()

if target_arch == "x86_64":
    BUILD_DEP_ARCH = "x86_64"
elif target_arch == "aarch64":
    BUILD_DEP_ARCH = "aarch64"
else:
    raise RuntimeError(f"不支持的架构: {target_arch}")

BUILD_DEP_ROOT = PYBIND_ROOT / ".." / ".." / "cpp" / BUILD_DEP_ARCH

print(f"使用 {BUILD_DEP_ARCH} 架构的构建依赖")
print(f"构建依赖根目录: {BUILD_DEP_ROOT}")

# 根据 BUILD_DDS_ONLY 决定检查哪些必需文件
if BUILD_DDS_ONLY:
    print("仅编译DDS")
    required_paths = [
        BUILD_DEP_ROOT / "include" / "common" / "dds.h",
        BUILD_DEP_ROOT / "include" / "common" / "py_dds.h",
        BUILD_DEP_ROOT / "lib" / "dds" / "libgdk_dds.so",
    ]
    # 只编译 bind_dds.cpp
    bind_files = [str(PYBIND_ROOT / "cpp" / "bind_dds.cpp")]
    # 只链接 gdk_dds
    link_libraries = ["gdk_dds"]
    # 定义宏，传递给编译器
    define_macros = [('BUILD_DDS_ONLY', '1')]
    module_name = "agibot_gdk.agibot_gdk"
    print(f"编译文件: {bind_files[0]}")
    print(f"模块名: {module_name}")
    print(f"链接库: {link_libraries}")
else:
    print("编译所有模块")
    required_paths = [
        BUILD_DEP_ROOT / "include" / "gdk" / "gdk.h",
        BUILD_DEP_ROOT / "lib" / "libgdk_adapter.so",
    ]
    # 编译所有 cpp 文件
    bind_files = sorted([str(f) for f in PYBIND_ROOT.glob("cpp/*.cpp")])
    # 链接 gdk_adapter 和 gdk_core
    link_libraries = ["gdk_adapter"]
    # 不定义宏
    define_macros = []
    module_name = "agibot_gdk.agibot_gdk"
    print(f"编译文件数: {len(bind_files)}")
    print(f"链接库: {link_libraries}")

# 检查必需文件是否存在
for path in required_paths:
    if not path.exists():
        raise RuntimeError(f"必要的文件不存在: {path}")

# 定义扩展模块
ext_modules = [
    Pybind11Extension(
        module_name,
        bind_files,
        include_dirs=[
            str(BUILD_DEP_ROOT / "include"),
            str(BUILD_DEP_ROOT / "include" / "common"),
            str(BUILD_DEP_ROOT / "include" / "gdk"),
            str(PYBIND_ROOT),
            pybind11.get_include(),
        ],
        libraries=link_libraries,
        runtime_library_dirs=[
            '$ORIGIN',
            str(PYBIND_ROOT / ".." / ".." / ".." / "lib"),
            str(BUILD_DEP_ROOT / "lib"),
            str(BUILD_DEP_ROOT / "lib" / "dds"),
            str(PYBIND_ROOT / ".."),
        ],
        library_dirs=[
            str(PYBIND_ROOT / ".." / ".." / ".." / "lib"),
            str(BUILD_DEP_ROOT / "lib"),
            str(BUILD_DEP_ROOT / "lib" / "dds"),
            str(PYBIND_ROOT / ".."),
        ],
        extra_link_args=[
            "-Wl,-rpath,$ORIGIN",
            "-Wl,--disable-new-dtags",  # 使用 DT_RPATH 而不是 DT_RUNPATH，让间接依赖也能找到同目录的库
        ],
        language='c++',
        cxx_std=20,
        define_macros=define_macros,
    ),
]

# 自定义安装类
class CustomInstall(install):
    """自定义安装类，确保Python文件被复制到agibot_gdk包中"""
    
    def run(self):

        super().run()
        
        install_lib = Path(self.install_lib)
        agibot_gdk_dir = install_lib / "agibot_gdk"
        
        agibot_gdk_dir.mkdir(parents=True, exist_ok=True)
        
        # 复制 __init__.py
        init_file = PYBIND_ROOT / "__init__.py"
        if init_file.exists():
            dest_file = agibot_gdk_dir / "__init__.py"
            shutil.copy2(init_file, dest_file)
            print(f"复制文件: {init_file} -> {dest_file}")
        
        # 复制 dds.py (从 python/dds.py 复制到 agibot_gdk/dds.py)
        dds_file = PYBIND_ROOT / "python" / "dds.py"
        if dds_file.exists():
            dest_file = agibot_gdk_dir / "dds.py"
            shutil.copy2(dds_file, dest_file)
            print(f"复制文件: {dds_file} -> {dest_file}")
        
        if BUILD_DDS_ONLY:
            dds_libs_dir = BUILD_DEP_ROOT / "lib" / "dds"
            if dds_libs_dir.exists():
                for src in dds_libs_dir.iterdir():
                    if not src.is_file() and not src.is_symlink():
                        continue
                    dest = agibot_gdk_dir / src.name
                    try:
                        if src.is_symlink():
                            target = os.readlink(src)
                            if dest.exists():
                                dest.unlink()
                            dest.symlink_to(target)
                            print(f"创建软链接: {dest} -> {target}")
                        else:
                            shutil.copy2(src, dest)
                            print(f"复制文件: {src} -> {dest}")
                    except Exception as e:
                        print(f"复制文件时出错: {e}")
        
        # 安装完成后删除旧的 agibot_gdk 文件夹
        old_agibot_gdk_dir = PYBIND_ROOT.parent / "agibot_gdk"
        if old_agibot_gdk_dir.exists():
            try:
                shutil.rmtree(old_agibot_gdk_dir)
                print(f"已删除旧的 agibot_gdk 文件夹: {old_agibot_gdk_dir}")
            except Exception as e:
                print(f"删除旧文件夹时出错: {e}")
        else:
            print(f"旧文件夹不存在，无需删除: {old_agibot_gdk_dir}")

def get_requirements():
    """从requirements.txt读取依赖"""
    requirements = []
    requirements_file = PYBIND_ROOT / "requirements.txt"
    if requirements_file.exists():
        with open(requirements_file, 'r') as f:
            for line in f:
                line = line.strip()
                # 跳过注释和空行
                if line and not line.startswith('#') and not line.startswith('sudo'):
                    requirements.append(line)
    return requirements

def get_version():
    """获取版本信息"""
    version_file = PROJECT_ROOT / "version"
    if version_file.exists():
        with open(version_file, 'r') as f:
            for line in f:
                if line.startswith('Version:'):
                    version = line.split(':', 1)[1].strip() 
                    return version
    return "2.1.0"

# 主设置
setup(
    name="agibot_gdk",
    version=get_version(),
    author="Agibot Team",
    author_email="support@agibot.com",
    description="Agibot GDK Python bindings for robot control and sensor data",
    url="https://github.com/agibot/gdk",
    packages=[], 
    ext_modules=ext_modules,
    cmdclass={
        'install': CustomInstall,
    },
    zip_safe=False,
    python_requires=">=3.8",
    install_requires=get_requirements(),
    classifiers=[
        "Development Status :: 4 - Beta",
        "Intended Audience :: Developers",
        "License :: OSI Approved :: MIT License",
        "Operating System :: POSIX :: Linux",
        "Programming Language :: Python :: 3",
        "Programming Language :: Python :: 3.8",
        "Programming Language :: Python :: 3.9",
        "Programming Language :: Python :: 3.10",
        "Programming Language :: Python :: 3.11",
        "Topic :: Scientific/Engineering :: Robotics",
    ],
    keywords="robotics, robot control, sensors, DDS, pybind11",
)