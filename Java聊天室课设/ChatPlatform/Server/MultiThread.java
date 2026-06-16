package ChatPlatform.Server;

import java.io.*;
import java.net.*;


public class MultiThread implements Runnable
{
    public MultiThread(ServerSocket serverSocket)
    {
        this.serverSocket = serverSocket;
    }
    
    private ServerSocket serverSocket;


    @Override
    public void run()
    {
        try
        {
            while(true)
            {
                Socket clientSocket = this.serverSocket.accept();
                System.out.println("新客户端连接：" + clientSocket.getRemoteSocketAddress());
                Thread AClient = new Thread(new ClientHandle(clientSocket));//先自动转为Runnable类
                AClient.start();
            }

        }catch(IOException e)
            {
                System.out.println("服务器等待连接时出现异常");
                e.printStackTrace();
            }
        


    }

}
