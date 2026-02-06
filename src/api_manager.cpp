#include "api_manager.h"

//WiFiClient client;


String getBalance(String address) {
    WiFiClientSecure client;
    if (WiFi.status() != WL_CONNECTED) {
        return "NO WiFi";
    }

    client.setInsecure();

    //String serverIP = "192.168.1.110";
    //String url = "http://" + serverIP +":5150/api/address/" + address;


    HTTPClient http;
    http.setTimeout(10000);
    client.setTimeout(10);

    String url = "https://mempool.space/api/address/" + address;

    if(http.begin(client, url)) {
        int httpCode = http.GET();

        if(httpCode > 0) {
            if (httpCode == HTTP_CODE_OK) {
                String payload = http.getString();

                JsonDocument doc;
                DeserializationError error = deserializeJson(doc, payload);

                if(!error) {
                    long long funded = doc["chain_stats"]["funded_txo_sum"];
                    long long spent = doc["chain_stats"]["spent_txo_sum"];
                    long long balanceSats = funded - spent;

                    return String(balanceSats) + " sats";
                } else {
                    return "Json Err";
                }
            }
            else {
                return "HTTP Err";
            }
            http.end();
        } else {
            return "Conn Err";
        }
        return "Err";
    }
}
