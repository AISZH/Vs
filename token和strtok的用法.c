char* token = strtok(input, "->");  // 以 "->" 为分隔符。token指向第一个分割出来的字符串.
                                    //strtok会修改原字符串，strtok 改 '\0' 的本质 —— 只改 “第一个分割点”，而非所有分隔符
                                    //使得每个分割出来的字符串都是一个独立的字符串！
    while (token != NULL) {
        int num = atoi(token);  // 字符串转整数
        insertTail(list, num);
        token = strtok(NULL, "->");  // 继续分割下一个，Null表示继续上次的位置，因为strtok使用的是静态变量！
    }

//  char *token=strtok(input,"->");
        while(token!=NULL){
            int num=atoi(token);
            insertTail(list,num);  //把每一个num放到链表中依次插入
            token=strtok(NULL,"->");  //strtok 真正 “记住” 的，是 “上一个分割结束的位置”
                                      //（一个指针，指向原始字符串中 “上一个 token 末尾的 \0 后面的字符”）
                                      //这个位置才是下一次分割的 “起点”。
        }


char *token(input,"->");
        while(token!=NULL){
            int num=atoi(token);
            insertTail(list,num);
            token=strtok(NULL,"->");


        }