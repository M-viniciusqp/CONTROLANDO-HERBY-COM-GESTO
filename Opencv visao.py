import cv2
import mediapipe as mp
import time
import requests

# IP do ESP (modo AP padrão do sketch acima)
ESP_IP = "192.168.4.1"   # se mudar o ESP para STA, substitua pelo IP do ESP na rede
ESP_CMD_URL = f"http://{ESP_IP}/cmd?c="

mp_hands = mp.solutions.hands
mp_drawing = mp.solutions.drawing_utils
hands = mp_hands.Hands(max_num_hands=1, min_detection_confidence=0.7)

def reconhecer_gesto(landmarks):
    # dedos: polegar, indicador, medio, anelar, mindinho
    dedos = []
    # polegar - comparação x (funciona para mão direita aproximada)
    dedos.append(1 if landmarks[4].x < landmarks[3].x else 0)
    # indicador
    dedos.append(1 if landmarks[8].y < landmarks[6].y else 0)
    # medio
    dedos.append(1 if landmarks[12].y < landmarks[10].y else 0)
    # anelar
    dedos.append(1 if landmarks[16].y < landmarks[14].y else 0)
    # mindinho
    dedos.append(1 if landmarks[20].y < landmarks[18].y else 0)

    # gestos simples
    if dedos == [0,1,0,0,0]:
        return "F"   # frente
    elif dedos == [1,1,1,1,1]:
        return "T"   # tras (mão aberta)
    elif dedos == [0,0,0,0,0]:
        return "P"   # parar
    elif dedos == [0,1,1,0,0]:
        return "D"   # direita
    elif dedos == [0,1,1,1,0]:
        return "E"   # esquerda
    else:
        return None

def send_cmd(cmd):
    try:
        url = ESP_CMD_URL + cmd
        r = requests.get(url, timeout=1.5)
        print("HTTP:", r.status_code, r.text.strip())
    except Exception as e:
        print("Erro ao enviar comando:", e)

cap = cv2.VideoCapture(0)
last_cmd = None
last_time = 0

while True:
    ret, frame = cap.read()
    if not ret:
        break

    frame_rgb = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
    results = hands.process(frame_rgb)

    if results.multi_hand_landmarks:
        for hand_landmarks in results.multi_hand_landmarks:
            mp_drawing.draw_landmarks(frame, hand_landmarks, mp_hands.HAND_CONNECTIONS)
            gesto = reconhecer_gesto(hand_landmarks.landmark)
            if gesto:
                # evita enviar o mesmo comando várias vezes por segundo
                now = time.time()
                if gesto != last_cmd or (now - last_time) > 0.7:
                    print("Gesto detectado:", gesto)
                    send_cmd(gesto)
                    last_cmd = gesto
                    last_time = now

    cv2.imshow("Visao Computacional", frame)
    if cv2.waitKey(1) & 0xFF == 27:  # ESC
        break

cap.release()
cv2.destroyAllWindows()
