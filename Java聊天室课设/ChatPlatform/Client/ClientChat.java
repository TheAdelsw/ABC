package ChatPlatform.Client;

import java.io.*;

public class ClientChat
{
    private ClientUI UI;
    private PrintWriter out;

    public ClientChat(PrintWriter out, ClientUI UI)
    {
        this.UI = UI;
        
        this.out = out;
        //通过匿名函数实现接口获得的多态性来解耦
        UI.setMsgSender((text)->{this.out.println(text);});

    }


    //覆写接口

}
