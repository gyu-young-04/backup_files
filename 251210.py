import numpy as np
import matplotlib.pyplot as plt
from tensorflow.keras.models import Sequential
from tensorflow.keras.layers import Dense
from tensorflow.keras.optimizers import Adam
from sklearn.model_selection import train_test_split
import time

#1. 데이터 생성 
def generate_trajectory_data(amplitude, num_points_per_side=20, time_steps=1):
    """
    직사각형 궤적 데이터를 생성합니다.
    입력: 이전 위치 (x, y)
    출력: 현재 위치 (x, y)
    """
    points = []
    
    # 상단 (x: -amp -> amp, y: amp)
    x_range_top = np.linspace(-amplitude, amplitude, num_points_per_side)
    y_top = np.full_like(x_range_top, amplitude)
    
    # 우측 (x: amp, y: amp -> -amp)
    y_range_right = np.linspace(amplitude, -amplitude, num_points_per_side)
    x_right = np.full_like(y_range_right, amplitude)
    
    # 하단 (x: amp -> -amp, y: -amp)
    x_range_bottom = np.linspace(amplitude, -amplitude, num_points_per_side)
    y_bottom = np.full_like(x_range_bottom, -amplitude)
    
    # 좌측 (x: -amp, y: -amp -> amp)
    y_range_left = np.linspace(-amplitude, amplitude, num_points_per_side)
    x_left = np.full_like(y_range_left, -amplitude)

    x_coords = np.concatenate([x_range_top, x_right, x_range_bottom, x_left])
    y_coords = np.concatenate([y_top, y_range_right, y_bottom, y_range_left])

    # 입력 (이전 위치)과 출력 (현재 위치) 데이터셋 생성
    # 실제값 (Actual)
    Y = np.vstack([x_coords, y_coords]).T
    # 이전 위치 (Input)
    X = np.roll(Y, shift=time_steps, axis=0) # time_steps 만큼 이전 시점 데이터
    
    # 첫 time_steps 개는 순환 학습을 위해 마지막 데이터로 대체 (또는 삭제 가능)
    # 여기서는 단순하게 이전 시점 데이터로 간주
    
    return X, Y, x_coords, y_coords

# 2. MLP 모델 정의 (단일 은닉층)
def build_mlp(input_dim, output_dim, hidden_units=64):
    model = Sequential([
        Dense(hidden_units, activation='relu', input_shape=(input_dim,)),
        Dense(output_dim)
    ])
    model.compile(optimizer=Adam(learning_rate=0.001), loss='mse')
    return model

# --- 3. 학습 및 테스트 함수 ---
def run_mlp_experiment(train_amp, test_amps, num_iterations=100000, model_arch=None):
    print(f"--- 🧠 MLP Case 1: Learning $\pm {train_amp}$ Trajectories ---")
    
    # 3-1. 학습 데이터 생성
    X_train_full, Y_train_full, _, _ = generate_trajectory_data(train_amp)
    
    # 3-2. 모델 정의 및 학습 시작
    if model_arch is None:
        model_arch = {'input_dim': 2, 'output_dim': 2, 'hidden_units': 64}
    
    model = build_mlp(model_arch['input_dim'], model_arch['output_dim'], model_arch['hidden_units'])
    
    # 학습 시작 시간 기록
    start_time = time.time()
    
    # 모델 학습 (100,000 iteration에 근사하게 epochs 설정)
    # 한 epoch = 모든 샘플을 한 번 학습
    # total points = 80 (4 * 20)
    # 100,000 iterations = 100000 / (80 / batch_size)
    batch_size = 32
    steps_per_epoch = int(np.ceil(len(X_train_full) / batch_size))
    epochs = int(np.ceil(num_iterations / steps_per_epoch))
    
    history = model.fit(
        X_train_full, Y_train_full, 
        epochs=epochs, 
        batch_size=batch_size, 
        verbose=0 # 학습 과정 출력 안 함
    )
    
    end_time = time.time()
    learning_time = end_time - start_time
    
    print(f"✅ Training completed in {learning_time:.2f} seconds.")

    # 3-3. 학습 곡선 시각화
    plt.figure(figsize=(6, 4))
    plt.plot(history.history['loss'], label='Loss (MSE)')
    plt.title('Learning Curve (Loss)')
    plt.xlabel('Epoch')
    plt.ylabel('Loss')
    plt.grid(True)
    plt.legend()
    plt.show()
    # 
    # 3-4. 테스트 및 결과 시각화
    plt.figure(figsize=(15, 5))
    
    for i, amp in enumerate(test_amps):
        X_test, Y_test, actual_x, actual_y = generate_trajectory_data(amp)
        Y_pred = model.predict(X_test, verbose=0)
        
        # Plotting
        plt.subplot(1, len(test_amps), i + 1)
        plt.plot(actual_x, actual_y, marker='o', linestyle='-', color='blue' if amp == 0.6 else 'red', label='real')
        plt.plot(Y_pred[:, 0], Y_pred[:, 1], marker='o', linestyle='-', color='orange', label='predict')
        
        plt.title(f'$\pm {amp}$ test')
        plt.xlabel('X')
        plt.ylabel('Y')
        plt.legend()
        plt.axis('equal')
        plt.grid(True)
        plt.xlim(-1.2, 1.2)
        plt.ylim(-1.2, 1.2)

    plt.suptitle(f'After Learning {num_iterations} iterations for $\pm {train_amp}$ trajectories', y=1.02)
    plt.tight_layout()
    plt.show()
    #     
    # 3-5. 시스템 및 네트워크 정보 요약
    print("\n--- 정보 ---")
    print(f"네트워크 아키텍처 (MLP, 단일 은닉층):")
    print(f"  입력층: 2 (이전 (x, y))")
    print(f"  은닉층: {model_arch['hidden_units']} (활성화 함수: ReLU)")
    print(f"  출력층: 2 (현재 (x, y))")
    print(f"  최적화 함수: Adam (LR=0.001), 손실 함수: MSE")
    print(f"학습 시간 ({num_iterations} iterations): {learning_time:.2f} 초")
    
    return model

# --- 4. 과제 실행 (MLP Case 1) ---
if __name__ == '__main__':
    # 학습: $\pm 0.7$ 궤적
    TRAIN_AMPLITUDE = 0.7
    # 테스트: $\pm 0.6, \pm 0.7, \pm 0.8$ 궤적
    TEST_AMPLITUDES = [0.7, 0.6, 0.8] 
    NUM_ITERATIONS = 10000

    # MLP Case 1 실행
    # (실제 실행 시 학습 곡선과 테스트 결과 화면이 출력)
    trained_mlp_model = run_mlp_experiment(
        train_amp=TRAIN_AMPLITUDE, 
        test_amps=TEST_AMPLITUDES, 
        num_iterations=NUM_ITERATIONS
    )