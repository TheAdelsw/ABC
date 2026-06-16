package ChatPlatform.Client;

import java.io.*;


//客户端用来监听服务端消息的线程

public class ClientMSGReceiver implements Runnable
{

    public ClientMSGReceiver(BufferedReader in, ClientUI UI)
    {
        this.UI = UI;
        this.in = in;
    }

    @Override
    public void run()
    {
        try
        {
            String msg;
            while((msg = this.in.readLine()) != null)
            {   
                //根据路由调用相关命令
                if(msg.startsWith("/"))
                {
                    if(msg.startsWith("/addUser"))
                    {
                        String[] parts = msg.split(" ",2);
                        UI.AddUser(parts[1]);
                    }
                    if(msg.startsWith("/removeUser"))
                    {
                        String[] parts = msg.split(" ",2);
                        UI.RemoveUser(parts[1]);
                    }
                    if(msg.startsWith("/clearUserdata"))
                    {
                        UI.ClearUserdata();
                    }
                }
                else
                {
                    UI.ReceviveMsg(msg);
                }
                
            }


        }catch(IOException e)
            {
                System.out.println("收听模块 与服务器断开连接");
                e.printStackTrace();
                
            }
    }

    private BufferedReader in;
    private ClientUI UI;

    
}