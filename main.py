import socket

esp_ip = "192.168.4.1"
esp_port = 8080
def connect():
    global client
    client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    client.connect((esp_ip, esp_port))

def test():
    try:
        connect()
        client.sendall("start".encode("ASCII"))
        response = client.recv(1024)
        print(f"收到服务器响应: {response.decode()}")
        print("成功")
    except Exception as e:
        print(f"发生错误: {e}")
        a = input("请任意键继续...")
    finally:
        client.close()
        # print("结束")

def control_direction():
    global data
    data = input("请输入指令: ")
    client.sendall(data.encode("ASCII"))



if __name__ == "__main__":
    test()
    connect()
    while True:
        control_direction()
        if data == "quit":
            prrint("结束")
            break
