#ifndef CORREOSMTP_H
#define CORREOSMTP_H

#include <Arduino.h>
// #include <ESP_Mail_Client.h>

class CorreoSMTP
{
public:
    CorreoSMTP();
    void enviarCorreo(const char *mensaje);

private:
    // SMTPSession smtp;
    // Session_Config config;
    // SMTP_Message message;
};

#endif
