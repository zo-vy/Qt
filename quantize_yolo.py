import os

# --- 强制屏蔽系统残留代理，解决 GitHub 连接超时卡死的问题 ---
os.environ['http_proxy'] = ''
os.environ['https_proxy'] = ''
os.environ['all_proxy'] = ''
os.environ['YOLO_OFFLINE'] = 'True'

import argparse
import sys
from ultralytics import YOLO


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--model', type=str, required=True, help='Path to .pt model')
    parser.add_argument('--format', type=str, default='onnx', help='Export format')
    parser.add_argument('--int8', action='store_true', help='Use INT8 quantization')
    args = parser.parse_args()

    print(f"--- 开始模型量化 ---")
    print(f"模型路径: {args.model}")
    print(f"量化类型: {'INT8' if args.int8 else 'FP16'}")
    sys.stdout.flush()

    try:
        model = YOLO(args.model)
        # 导出模型并进行量化
        export_path = model.export(format=args.format, int8=args.int8)
        print(f"--- 量化结束！模型保存至: {export_path} ---")
    except Exception as e:
        print(f"量化失败: {str(e)}")

    sys.stdout.flush()


if __name__ == '__main__':
    main()