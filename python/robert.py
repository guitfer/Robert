import asyncio
import serial
import time
from winsdk.windows.ui.notifications.management import UserNotificationListener
from winsdk.windows.ui.notifications import NotificationKinds

# --- CONFIGURACIÓN ---
PUERTO_ARDUINO = 'COM4'
BAUD_RATE = 9600

# Intentamos conectar con el Arduino
try:
    arduino = serial.Serial(PUERTO_ARDUINO, BAUD_RATE, timeout=1)
    print(f"Conectado exitosamente al Arduino en {PUERTO_ARDUINO}")
    time.sleep(2) # Esperar a que el Arduino se reinicie al conectar
except Exception as e:
    print(f"Error conectando al Arduino: {e}")
    print("Asegúrate de que el puerto sea correcto y el IDE de Arduino esté cerrado.")
    exit()

def enviar_al_arduino(mensaje):
    # Limpiamos acentos o caracteres raros que la LCD no pueda leer bien
    mensaje = mensaje.encode('ascii', 'ignore').decode('ascii')
    # Enviamos el mensaje con un salto de línea al final
    arduino.write((mensaje + '\n').encode('utf-8'))
    print(f"-> Enviado al Arduino: {mensaje}")

async def monitor_notificaciones():
    listener = UserNotificationListener.current
    
    # Pedir permiso a Windows para leer las notificaciones
    acceso = await listener.request_access_async()
    
    if acceso != 1: # 1 significa 'Permitido'
        print("ERROR: Windows denegó el permiso para leer notificaciones.")
        print("Ve a Configuración > Privacidad > Notificaciones y permite el acceso a las aplicaciones.")
        return

    print("Escuchando notificaciones de Windows... (Presiona Ctrl+C para detener)")
    
    # Guardamos los IDs de las notificaciones que ya vimos para no repetirlas
    notificaciones_vistas = set()

    while True:
        # Obtenemos las notificaciones actuales en el centro de actividades
        notificaciones = await listener.get_notifications_async(NotificationKinds.TOAST)
        
        for notif in notificaciones:
            if notif.id not in notificaciones_vistas:
                notificaciones_vistas.add(notif.id)
                
                try:
                    # Extraer el nombre de la app y el texto de la notificación
                    app_name = notif.app_info.display_info.display_name
                    bindings = notif.notification.visual.bindings
                    
                    if bindings:
                        textos = bindings[0].get_text_elements()
                        if textos:
                            # El primer texto suele ser el título o el remitente
                            titulo = textos[0].text
                            mensaje_final = f"{app_name}:{titulo}"
                            
                            # Lo enviamos al Arduino (tu LCD mostrará los primeros 16 caracteres)
                            enviar_al_arduino(mensaje_final)
                except Exception as e:
                    # Ignorar errores de formato en notificaciones raras
                    pass
        
        # Esperamos 2 segundos antes de volver a revisar
        await asyncio.sleep(2)

# Iniciar el programa
if __name__ == "__main__":
    try:
        asyncio.run(monitor_notificaciones())
    except KeyboardInterrupt:
        print("\nPrograma terminado por el usuario.")
        arduino.close()