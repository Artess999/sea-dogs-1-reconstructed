// Helper used by CORE_ACTION::RunAction (kept as an inline TU helper so the
// parser keeps the reference's quoted-token shape).
static bool ParseQuotedValue(char **cursor, int *remain, char *out)
{
    char *token = *cursor;
    int length = 0;
    if (*token != '"')
    {
        char tokenChar = *token;
        bool found = false;
        while (tokenChar)
        {
            tokenChar = token[++length];
            if (tokenChar == '"')
            {
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }
    int valueEnd = length + 1;
    char *value = &token[valueEnd];
    if (*value != '"')
    {
        char valueChar = *value;
        bool found = false;
        while (valueChar)
        {
            valueChar = token[++valueEnd];
            if (valueChar == '"')
            {
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }
    token[valueEnd] = 0;
    *cursor = &token[valueEnd + 1];
    strcpy(out, value);
    *remain += -1 - valueEnd;
    return true;
}

static int FindPlayerByName(CORE_ACTION *action, const char *name)
{
    for (int i = 0; i < action->m_playerCount; ++i)
    {
        if (!_strcmpi(action->m_players[i]->m_profile.name, name))
            return i;
    }
    return -1;
}
