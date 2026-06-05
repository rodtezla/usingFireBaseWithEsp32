
// sketch written by Michael Tumwesigire :)
#include <WiFi.h>
#include <ESP32Firebase.h>

#include <WiFi.h>
#include <WiFiManager.h>
WiFiManager wm;

#define FIREBASE_URL "replace with your firebase url"  
Firebase firebase(FIREBASE_URL);

void setup() {
      Serial.begin(115200);
      
      // wm.resetSettings(); // uncomment this line if you want to reset and wipe stored SSID and passwords by the esp library
      
      bool res;  
      res = wm.autoConnect("Connect project to Internet","password"); // Set your Access point SSID and password for temporary remote configuring
      if (!res){
          Serial.println("esp32 failed to establish an internet connection !!");
          ESP.restart(); // restart esp32 to re-try establishing a connection
      } 
      else {
          Serial.println("esp32 connected to internet :)");
          Serial.print("IP address: ");
          Serial.println(WiFi.localIP());           
      }
    
    /*
      how to interact with the real time firebase database:
      
      // Examples of setting String, integer and float values.
      firebase.setString("Example/string", "It's Working");
      firebase.setInt("Example/setInt", 123);
      firebase.setFloat("Example/setFloat", 45.32);
    
      // Examples of pushing String, integer and float values.
      firebase.pushString("push", "Hello");
      firebase.pushInt("push", 789);
      firebase.pushFloat("push", 89.54);
    
      // Example of getting a String.
      String data1 = firebase.getString("Example/setString");
      Serial.print("Received String:\t");
      Serial.println(data1);
    
      // Example of getting an int.
      int data2 = firebase.getInt("Example/setInt");
      Serial.print("Received Int:\t\t");
      Serial.println(data2);
    
      // Example of getting a float.
      float data3 = firebase.getFloat("Example/setFloat");
      Serial.print("Received Float:\t\t");
      Serial.println(data3);
    
      // Example of data deletion.
      firebase.deleteData("Example");
    */
}

void loop() {
      String subCollectionPath = "firebase/string"; // Location in the firebase database  
                                                    // to store the value of the key(similar  
                                                    // to a computer folder sub directory)
      while (Serial.available() > 0) {
            // sending a string value to firebase 
            String inputFromMonitor = Serial.readStringUntil('\n');  // Read until newline
            inputFromMonitor.trim(); // Remove any extra whitespace or newline characters 
                                     //  to make sure only the string data is stored 
            Serial.println(inputFromMonitor);
            
            firebase.setString(subCollectionPath, inputFromMonitor);
            Serial.println("Check Firebase to see if it was received");

            // You can use other examples in the comment section of setup for sending other 
            // datatypes and interacting with firebase
      }
}
