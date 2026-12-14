// 追加書き込みにする

    inputFile = fopen(inputFilename, "r");
    if (inputFile == NULL) {
        fprintf(stderr, "入力ファイルを開くことができません。\n");
        return 1;
    }

    // ユーザー名の読み込み
    for (i = 0; i < NUM_USERS; i++) {
        if (fgets(usernames[i], MAX_NAME_LEN, inputFile) == NULL) {
            fprintf(stderr, "入力ファイルからデータを読み取ることができません。\n");
            fclose(inputFile);
            return 1;
        }
