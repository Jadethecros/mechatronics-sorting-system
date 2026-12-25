import java.io.*;
import java.net.Socket;
import java.net.UnknownHostException;

public class Internet {

     static Socket socket;
     static OutputStream out;
     static BufferedReader reader;
     static String line;


     public static void connect(){
          try{
               socket = new Socket("192.168.4.1", 1234);
               out = socket.getOutputStream();
               reader = new BufferedReader(new InputStreamReader(socket.getInputStream()));

          } catch (IOException e) {
               throw new RuntimeException(e);
          }


     }

}
