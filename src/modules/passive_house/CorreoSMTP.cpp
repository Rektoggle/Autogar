#include "CorreoSMTP.h"
#include <WiFi.h>
#include <ESP_Mail_Client.h>

// Parámetros del correo SMTP
#define SMTP_HOST "smtp.tu-servidor.com"
#define SMTP_PORT esp_mail_smtp_port_587
#define AUTHOR_EMAIL "davidgrcdiaz@gmail.com"
#define AUTHOR_PASSWORD "kdgbdvsugutzbflt"
#define RECIPIENT_EMAIL "davidgrcdiaz@gmail.com"
#define SMTP_SUBJECT "Alarma activada"

SMTPSession smtp;
Session_Config config;
SMTP_Message message;

// Definir el correo SMTP y mensaje
CorreoSMTP::CorreoSMTP() {
  smtp.debug(1);
  message.sender.name = "Alarma ESP32";
  message.sender.email = AUTHOR_EMAIL;
  message.subject = F(SMTP_SUBJECT);
  message.addRecipient(F("Someone"), RECIPIENT_EMAIL);

  /* Set the session config */
  config.server.host_name = SMTP_HOST;
  config.server.port = SMTP_PORT;
  config.login.email = AUTHOR_EMAIL;
  config.login.password = AUTHOR_PASSWORD;
}

void CorreoSMTP::enviarCorreo(const char* mensaje) {
    message.text.content = mensaje;
    
    // Conectar al servidor SMTP
    if (!smtp.connect(&config)) {
        Serial.println("No se pudo conectar al servidor SMTP");
        return;
    }

    // Enviar el correo
    if (!MailClient.sendMail(&smtp, &message)) {
        Serial.println("Error al enviar el correo");
    } else {
        Serial.println("Correo enviado");
    }
}
