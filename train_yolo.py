import argparse
import sys
from ultralytics import YOLO

def main():
    # 接收来自 Qt C++ 传来的参数
    parser = argparse.ArgumentParser(description="YOLOv8 Training Script")
    parser.add_argument('--data', type=str, required=True, help='Path to data.yaml')
    parser.add_argument('--epochs', type=int, default=10, help='Number of epochs')
    parser.add_argument('--batch', type=int, default=8, help='Batch size')
    args = parser.parse_args()

    print(f"--- 开始 YOLOv8 训练 ---")
    print(f"数据集: {args.data}")
    print(f"轮数(Epochs): {args.epochs}, 批次(Batch): {args.batch}")
    sys.stdout.flush() # 确保 Qt 能实时读取到 print 输出

    try:
        # 加载预训练的 YOLOv8n 模型
        model = YOLO('yolov8n.pt')

        # 开始训练
        results = model.train(
            data=args.data,
            epochs=args.epochs,
            batch=args.batch,
            imgsz=640,
            project='D:/traffic/runs', # 训练结果保存路径
            name='traffic_train'
        )
        print("--- 训练完成！结果已保存到 D:/traffic/runs ---")
    except Exception as e:
        print(f"训练发生错误: {str(e)}")

    sys.stdout.flush()

if __name__ == '__main__':
    main()