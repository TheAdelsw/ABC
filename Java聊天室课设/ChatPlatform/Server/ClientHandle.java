package ChatPlatform.Server;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.OutputStreamWriter;
import java.io.PrintWriter;
import java.net.Socket;
import java.nio.charset.StandardCharsets;

public class ClientHandle implements Runnable
{
    public ClientHandle(Socket socket)
    {
        this.socket = socket;
    }

    private Socket socket;
    private String ClientName;

    @Override
    public void run()
    {
        try
        {
            //套接字输入输出流
            BufferedReader in = new BufferedReader
            (new InputStreamReader(socket.getInputStream(),StandardCharsets.UTF_8));

            PrintWriter out = new PrintWriter
            (new OutputStreamWriter(socket.getOutputStream(),StandardCharsets.UTF_8), true);

            //第一条消息是用户名消息
            
            String username = in.readLine();

            //判断重名
            if (Server.OnlineUsers.containsKey(username)) 
            {
                out.println("SAMEUSER");
                socket.close();
                return;//重名服务端分发的线程结束 并且向客户端发送重名信息
            }
            else out.println("OK");
            
            //不重名则继续
            this.ClientName = username;
            //向服务端存储用户信息
            Server.OnlineUsers.put(this.ClientName, out);

            //向服务器端发送上线消息
            System.out.println
            (username + " 上线了 当前在线(" 
            + Server.OnlineUsers.size() + "人): " 
            + String.join(", ", Server.OnlineUsers.keySet()));
            //广播给所有人
            Server.broadcast("[系统] :" + username + " 加入了聊天室");
            Server.addUserMsg(username);
            //为刚刚上线的该用户更新所有在线用户
            Server.dumpUsersToMsg(out);

            out.println("[系统] 查询在线用户 /users\n[系统] 私聊用户/msg 用户 内容\n[系统] 广播发送 直接发送即可");

            String msg;
            while ((msg = in.readLine()) != null) 
            {
                
                // 所有消息先打印到服务端控制台
                System.out.println("[" + ClientName + "] " + msg);
                // 命令解析
                if (msg.startsWith("/msg "))
                {
                    // 私聊：/msg 用户名 消息内容
                    // split(" ", 3) 表示最多切 3 段：（/msg）（用户名）（消息内容）
                    String[] parts = msg.split(" ", 3);
                    if (parts.length < 3)
                    {
                        out.println("[系统] 格式错误 正确格式: /msg 用户名 消息内容");
                    }
                    else
                    {
                        String targetName = parts[1];
                        String content = parts[2];
                        // 同时给发送者自己也回显一份
                        out.println("[系统] 你对 " + targetName + " 说: " + content);

                        Server.privateMsg(ClientName, targetName, content);
                    }
                }
                else if (msg.equals("/users"))
                {
                    // 查看在线用户列表
                    out.println("[系统] 在线用户(" + Server.OnlineUsers.size() 
                        + "人): " + String.join(", ", Server.OnlineUsers.keySet()));
                }
                else
                {
                    // 普通消息 → 广播给所有人
                    Server.broadcast("[用户] " + ClientName + " : " + msg);
                }



            }

        }catch(IOException e)
            {
                System.out.println(this.ClientName + "连接断开");
                //e.printStackTrace();
            }finally
                {   
                    //防止未命名时退出出错
                    if(this.ClientName != null)
                    {
                        Server.OnlineUsers.remove(ClientName);
                        Server.removeUserMsg(ClientName);
                        Server.broadcast("[系统] :" + ClientName + " 离开了聊天室");
                        System.out.println(ClientName + " 下线了 当前在线("
                            + Server.OnlineUsers.size() + "人): "
                            + String.join(", ", Server.OnlineUsers.keySet()));
                    }

                    try{socket.close(); } catch(IOException e){};
                }


        
    }
    


}
