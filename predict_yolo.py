import argparse
import sys
from ultralytics import YOLO
import cv2

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--model', type=str, required=True)
    parser.add_argument('--source', type=str, required=True)
    args = parser.parse_args()

    try:
        model = YOLO(args.model)
        results = model.predict(source=args.source, save=False, device='cpu')

        res = results[0]
        im_array = res.plot() # 获取带框的图像

        save_path = "D:/traffic/traffic/temp_result.jpg"
        cv2.imwrite(save_path, im_array)

        # 🌟 核心修改：提取置信度最高的目标类别和分数
        db_cls = "None"
        db_conf = 0.0
        if len(res.boxes) > 0:
            max_idx = res.boxes.conf.argmax().item()
            cls_id = int(res.boxes.cls[max_idx].item())
            db_conf = float(res.boxes.conf[max_idx].item())
            db_cls = model.names[cls_id] # 获取真实的类别名字，比如 '11', 'object'

        print(f"--- 推理完成 ---")
        # 将图片路径、类别名字、置信度拼接在一起发给 C++
        print(f"RESULT_IMAGE:{save_path}|{db_cls}|{db_conf:.3f}")
    except Exception as e:
        print(f"推理错误: {str(e)}")
    sys.stdout.flush()

if __name__ == '__main__':
    main()