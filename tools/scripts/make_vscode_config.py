import os
import re
import json

def get_enabled_macros(config_file):
    """从 .config 文件中读取使能的宏定义并去掉 CONFIG_ 前缀"""
    defines = set()
    
    try:
        with open(config_file, 'r') as file:
            for line in file:
                line = line.strip()
                # 查找启用的配置项（以 =y 或 =m 结尾）
                if line.endswith('=y') or line.endswith('=m'):
                    # 去掉 CONFIG_ 前缀
                    macro = line.split('=')[0][7:]
                    defines.add(macro)
    except Exception as e:
        print(f"Error reading {config_file}: {e}")
    
    return defines

def parse_rtconfig(rtconfig_path):
    """解析.rtconfig.h文件获取PRJ_CHIP和PRJ_BOARD的值"""
    chip, board = None, None
    try:
        with open(rtconfig_path, 'r', encoding='utf-8') as f:
            content = f.read()
            # 使用正则表达式匹配宏定义
            chip_match = re.search(r'#define\s+PRJ_CHIP\s+"(\w+)"', content)
            board_match = re.search(r'#define\s+PRJ_BOARD\s+"([\w-]+)"', content)
            if chip_match:
                chip = chip_match.group(1)
            if board_match:
                board = board_match.group(1)
    except Exception as e:
        print(f"Error parsing .rtconfig.h: {e}")
    return chip, board

def build_basic_vscode_config(output_dir, config_file, vscode_config_file, manual_defines=None):
    """构建VSCode配置文件，动态生成includePath"""
    # 解析芯片型号和开发板型号
    rtconfig_path = os.path.join(output_dir, "rtconfig.h")
    chip, board = parse_rtconfig(rtconfig_path)
    if not chip or not board:
        raise ValueError("PRJ_CHIP/PRJ_BOARD not found in .rtconfig.h")

    # 动态生成include路径
    include_paths = [
        "${workspaceFolder}\\*",
        "${workspaceFolder}\\application\\rt-thread\\**",
        "${workspaceFolder}\\bsp\\artinchip\\drv\\**",
        "${workspaceFolder}\\bsp\\artinchip\\hal\\**",
        "${workspaceFolder}\\bsp\\artinchip\\include\\**",
        f"${{workspaceFolder}}\\bsp\\artinchip\\sys\\{chip}\\**",
        "${workspaceFolder}\\bsp\\common\\**",
        "${workspaceFolder}\\bsp\\examples\\**",
        "${workspaceFolder}\\bsp\\peripheral\\**",
        "${workspaceFolder}\\kernel\\rt-thread\\**",
        "${workspaceFolder}\\kernel\\common\\**",
        "${workspaceFolder}\\packages\\**",
        f"${{workspaceFolder}}\\target\\{chip}\\common\\**",
        f"${{workspaceFolder}}\\target\\{chip}\\{board}\\**"
    ]

    # 读取宏定义配置
    defines = get_enabled_macros(config_file)
    if manual_defines:
        defines.update(manual_defines)

    # 生成配置文件
    vscode_config = {
        "configurations": [{
            "name": "RT-Thread",
            "includePath": include_paths,
            "defines": list(defines),
            "compilerPath": "${workspaceFolder}/toolchain/bin/riscv64-unknown-elf-gcc.exe",
            "cStandard": "c99",
            "cppStandard": "c++11",
            "intelliSenseMode": "gcc-x64"
        }],
        "version": 4
    }

    try:
        os.makedirs(os.path.dirname(vscode_config_file), exist_ok=True)
        with open(vscode_config_file, 'w') as f:
            json.dump(vscode_config, f, indent=4)
        print(f"Configuration saved to {vscode_config_file}")
    except Exception as e:
        print(f"Error writing configuration: {e}")

if __name__ == "__main__":
    output_dir = "../../"  # 项目根目录
    config_file = "../../.config"
    vscode_config_file = "../../.vscode/c_cpp_properties.json"
    manual_defines = ["__RTTHREAD__", "MY_MANUAL_DEFINE2"]
    
    build_basic_vscode_config(output_dir, config_file, vscode_config_file, manual_defines)