#######################################################################################################################
# DISCLAIMER
# This software is supplied by Renesas Electronics Corporation and is only intended for use with Renesas products. No
# other uses are authorized. This software is owned by Renesas Electronics Corporation and is protected under all
# applicable laws, including copyright laws.
# THIS SOFTWARE IS PROVIDED "AS IS" AND RENESAS MAKES NO WARRANTIES REGARDING
# THIS SOFTWARE, WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING BUT NOT LIMITED TO WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. ALL SUCH WARRANTIES ARE EXPRESSLY DISCLAIMED. TO THE MAXIMUM
# EXTENT PERMITTED NOT PROHIBITED BY LAW, NEITHER RENESAS ELECTRONICS CORPORATION NOR ANY OF ITS AFFILIATED COMPANIES
# SHALL BE LIABLE FOR ANY DIRECT, INDIRECT, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES FOR ANY REASON RELATED TO
# THIS SOFTWARE, EVEN IF RENESAS OR ITS AFFILIATES HAVE BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.
# Renesas reserves the right, without notice, to make changes to this software and to discontinue the availability of
# this software. By using this software, you agree to the additional terms and conditions found by accessing the
# following link:
# http://www.renesas.com/disclaimer
#
# Copyright (C) 2023-2024 Renesas Electronics Corporation. All rights reserved.
#######################################################################################################################
import sys
import argparse
from pathlib import Path
import platform

# To append the drpai tvm plug path
sys.path.append(str(Path(__file__).resolve().parent.parent))
import drpai_tvm_plug_eng  # noqa

registered_commands = None
if platform.system() == "Windows":
    import commands.rumi.deploy_model  # noqa
    import commands.rumi.quantize_model  # noqa
    import commands.rumi.get_ethos_config  # noqa
    import commands.common.get_model_info  # noqa
    registered_commands = {
        'rumi deploy': ("Deploy a model with RUMI", commands.rumi.deploy_model.main),
        'rumi quantize': ("Quantize a model with RUMI", commands.rumi.quantize_model.main),
        'rumi get_ethos_config': ("Get a ethos system config from RUMI", commands.rumi.get_ethos_config.main),
        'comm get_model_info': ("Get a model information", commands.common.get_model_info.main)
    }
elif platform.system() == "Linux":
    # To avoid the segmentation fault, firstly import tensorflow library
    import tensorflow as tf  # noqa
    import commands.common.get_model_info  # noqa
    registered_commands = {
        'comm get_model_info': ("Get a model information", commands.common.get_model_info.main)
    }
else:
    raise RuntimeError(f"Unsupported system was detected: {platform.system()}")


def build_parser():
    desc = "Available commands:\n"
    for cmd, (desc_text, _) in registered_commands.items():
        desc += f"  {cmd:<18} {desc_text}\n"

    parser = argparse.ArgumentParser(
        prog="cli.py",
        description=desc,
        formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument("top_command", nargs="?", help="Main command (e.g. rumi)")
    parser.add_argument("sub_command", nargs="?", help="Subcommand (e.g. deploy, quantize, get_ethos_config)")
    parser.add_argument("args", nargs=argparse.REMAINDER, help="Arguments for subcommand")
    return parser


def dispatch(argv):

    parser = build_parser()
    args = parser.parse_args(argv)

    if not args.top_command or not args.sub_command:
        parser.print_help()
        return

    command_key = f"{args.top_command} {args.sub_command}"

    if command_key not in registered_commands:
        print(f"Unknown command: {command_key}")
        parser.print_help()
        sys.exit(1)

    _, handler = registered_commands[command_key]

    # Run the main() function for specified command
    handler(args.args)


if __name__ == '__main__':
    dispatch(sys.argv[1:])
