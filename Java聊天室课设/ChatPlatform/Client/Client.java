package ChatPlatform.Client;

import java.io.*;
import java.net.InetSocketAddress;
import java.net.Socket;
import java.nio.charset.StandardCharsets;
import java.util.concurrent.atomic.AtomicBoolean;



public class Client 
{

    /* private String ServerIP = "127.0.0.1";
    private int ServerPort = 8888; */

    

    public static void main(String args[])
    {
        //往内部改写数据要求使用final  所以只能使用fianl数组来传输数据
        final Socket[] socket = new Socket[1];
        final String[] username = new String[1];
        //原子布尔实时反映值状态
        AtomicBoolean logindone = new AtomicBoolean(false);
        final BufferedReader[] in = new BufferedReader[1];
        final PrintWriter[] out = new PrintWriter[1];

        //登录界面的登录回调函数
        LoginUI Login = new LoginUI((ip,port,name)->
        {
            Socket s = null;
            try
            {
                s = new Socket();
                s.connect(new InetSocketAddress(ip,port),3000);

                in[0] = new BufferedReader
                (new InputStreamReader(s.getInputStream(),StandardCharsets.UTF_8));

                out[0] = new PrintWriter
                (new OutputStreamWriter(s.getOutputStream(),StandardCharsets.UTF_8), true);

                out[0].println(name);
                String response = in[0].readLine();
                if(response != null && response.equals("SAMEUSER"))
                {
                    s.close();
                    logindone.set(false);
                    return false;
                }
                socket[0] = s;
                username[0] = name;
                logindone.set(true);
                return true;

            }catch(IOException e)
                {
                    System.out.println("登录界面出现问题");
                    logindone.set(false);
                    return false;
                }
        });

        
        //原子布尔阻塞进程
        while(logindone.get() == false)
        {
            try { Thread.sleep(200); } catch (InterruptedException e) { break; }
        }
        ClientUI UI = new ClientUI(username[0]);
        ClientMSGReceiver Receiver = new ClientMSGReceiver(in[0], UI);
        new Thread(Receiver).start();
        ClientChat Chat = new ClientChat(out[0],UI);


        //int loop = 1;
        //while(loop == 1){}
        //实际由UI界面关闭而清理
        //try{socket[0].close(); } catch(IOException e){};
        

    }
    




}
