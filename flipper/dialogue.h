#pragma once
#include "buddy.h"

typedef struct { const char *ru, *en; } Line;
typedef struct { Line question, options[3], replies[3]; } Scene;
typedef struct { Line you, partner; } Turn;

static const Line actions[ActionCount] = {
    {"ПОФЛИРТОВАТЬ", "FLIRT"},
    {"ВОЗДУШНЫЙ ПОЦЕЛУЙ", "BLOW A KISS"},
    {"ГОРЯЧАЯ ШУТКА", "SPICY JOKE"},
    {"ПРАВДА ИЛИ ДЕЙСТВИЕ", "TRUTH OR DARE"},
    {"ИСПОЛНИТЬ ЖЕЛАНИЕ", "GRANT A WISH"},
    {"НАЧАТЬ ПЕРЕПИСКУ", "START A CHAT"},
    {"ПРОЯВИТЬ НЕЖНОСТЬ", "SHOW AFFECTION"},
    {"НОЧНОЕ СООБЩЕНИЕ", "GOODNIGHT TEXT"}
};
static const Scene chats[2][TOPICS] = {
    {
        {{"СКУЧАЕШЬ ПО МНЕ ИЛИ ПО НЕПРИЯТНОСТЯМ?", "MISS ME OR THE TROUBLE I BRING?"},
            {{"ПО ТЕБЕ.", "YOU, OBVIOUSLY."}, {"А ЕСТЬ РАЗНИЦА?", "THERE'S A DIFFERENCE?"}, {"Я СКУЧАЮ ПО ТИШИНЕ.", "I MISS THE QUIET."}},
            {{"ТОГДА ЖДУ У ДВЕРИ.", "MEET ME AT THE DOOR."}, {"ВОТ И Я ТАК ДУМАЮ.", "THAT'S MY GUY."}, {"ЛАДНО. НЕ ШУМЛЮ.", "FINE. I'LL KEEP IT DOWN."}}},
        {{"ТВОЯ КУРТКА У МЕНЯ. ВЕРНУТЬ?", "GOT YOUR JACKET. WANT IT BACK?"},
            {{"ОСТАВЬ. НОЧИ ХОЛОДНЫЕ.", "KEEP IT. COLD NIGHTS."}, {"ТОЛЬКО ВМЕСТЕ С ТОБОЙ.", "ONLY IF YOU COME TOO."}, {"КЛЮЧИ ВЕРНИ.", "JUST THE KEYS."}},
            {{"Я В НЕЙ КАК В ТВОИХ ОБЪЯТИЯХ.", "FEELS LIKE A HUG FROM YOU."}, {"ЗАБИРАЙ НАС ОБЕИХ.", "COME GET US BOTH."}, {"И ТЕБЕ ДОБРЫЙ ВЕЧЕР.", "GOOD EVENING TO YOU TOO."}}},
        {{"СБЕЖИМ НА ЧАС. КУДА ЕДЕМ?", "ONE HOUR TO ESCAPE. WHERE TO?"},
            {{"К МОРЮ. ВОЗЬМУ ПЛЕД.", "THE BEACH. I'LL PACK."}, {"ТУДА, ГДЕ НАС НЕ ЗНАЮТ.", "LET'S GET LOST."}, {"У МЕНЯ ДЕЛА.", "I'M BUSY."}},
            {{"С МЕНЯ КЛУБНИКА.", "I'LL BRING BERRIES."}, {"ТОГДА ТЫ СЕГОДНЯ МОЙ НЕЗНАКОМЕЦ.", "BE MY STRANGER TONIGHT."}, {"А Я УЖЕ ОБУЛАСЬ.", "I HAD MY SHOES ON."}}},
        {{"УГАДАЙ, ЧТО У МЕНЯ ЗА СПИНОЙ?", "GUESS WHAT I'M HIDING BEHIND ME."},
            {{"ДВА БИЛЕТА В КИНО?", "TWO MOVIE TICKETS?"}, {"МОЯ РУБАШКА?", "MY SHIRT?"}, {"СДАЮСЬ.", "I GIVE UP."}},
            {{"И ПОПКОРН. ТЫ МЕНЯ РАСКУСИЛ.", "AND POPCORN. YOU KNOW ME."}, {"ОСТОРОЖНО. ЕЩЕ ОДНА ДОГАДКА И ТЫ ПОПАЛ.", "ONE MORE GUESS AND YOU'RE IN TROUBLE."}, {"А ГДЕ АЗАРТ, ДЖЕЙСОН?", "WHERE'S THE FUN IN THAT?"}}},
        {{"В ЛИФТЕ ЗАСТРЯЛИ БЫ ВДВОЕМ. СТРАШНО?", "STUCK IN A LIFT WITH ME. SCARED?"},
            {{"С ТОБОЙ СПОКОЙНО.", "I TRUST YOU."}, {"БОЮСЬ, НАС СПАСУТ.", "ONLY OF BEING SAVED."}, {"ПОЙДУ ПО ЛЕСТНИЦЕ.", "I'LL TAKE THE STAIRS."}},
            {{"ТОГДА ДАЙ РУКУ.", "THEN HOLD MY HAND."}, {"НЕ НАЖИМАЙ КНОПКУ.", "DON'T PUSH THE BUTTON."}, {"СБЕЖАЛ ОТ ВОПРОСА!", "NICE DODGE!"}}},
        {{"ПАРИ НА ПОЦЕЛУЙ. КТО ПЕРВЫЙ МОРГНЕТ?", "A KISS SAYS YOU BLINK FIRST. DEAL?"},
            {{"Я УЖЕ МОРГНУЛ.", "I BLINKED ALREADY."}, {"ТЫ ЖУЛЬНИЧАЕШЬ.", "YOU'RE CHEATING."}, {"НЕ ИГРАЮ.", "NOT PLAYING."}},
            {{"ПЛАТИТЬ БУДЕШЬ СРАЗУ?", "PAYING UP NOW?"}, {"ГУБЫ ОТВЛЕКАЮТ, ДА?", "DISTRACTED BY MY LIPS?"}, {"ТОГДА Я В ПЛЮСЕ.", "I WIN BY DEFAULT."}}},
        {{"НА КРЫШЕ ТИХО. ТЕБЕ ВИДНО ЗВЕЗДЫ?", "QUIET UP HERE. CAN YOU SEE STARS?"},
            {{"СМОТРЮ НА ТУ ЖЕ ЛУНУ.", "SAME MOON AS YOURS."}, {"ОДНУ. В КЕПКЕ.", "ONE IN A CAP."}, {"ТОЛЬКО ПРОБКИ.", "JUST TRAFFIC."}},
            {{"КАК БУДТО ТЫ РЯДОМ.", "FEELS LIKE YOU'RE HERE."}, {"ТЫ ЭТО ДАВНО ПРИДУМАЛ?", "BEEN SAVING THAT ONE?"}, {"СМОТРИ ВЫШЕ, УМНИК.", "LOOK UP, GENIUS."}}},
        {{"В ЗАКУСОЧНОЙ ОСТАЛСЯ ОДИН КУСОК ПИРОГА.", "ONE SLICE OF PIE LEFT AT THE DINER."},
            {{"ДЕЛИМ ПОПОЛАМ.", "WE SPLIT IT."}, {"КОРМИТЬ С ЛОЖКИ?", "WANT ME TO FEED YOU?"}, {"Я УЖЕ СЪЕЛ.", "I ATE IT."}},
            {{"И ДВЕ ВИЛКИ. ИДЕТ.", "TWO FORKS. DEAL."}, {"ЗАКАЖИ СТОЛ В УГЛУ.", "GET A CORNER BOOTH."}, {"ЗАПОМНЮ ЭТО ПРЕДАТЕЛЬСТВО.", "I'LL REMEMBER THIS BETRAYAL."}}},
        {{"КОГО ТЫ ТАК СМЕШИЛ У БАРА ВЧЕРА?", "WHO WAS LAUGHING AT THE BAR LAST NIGHT?"},
            {{"РАССКАЗАЛ ПРО НАС.", "TOLD OUR STORY."}, {"РЕВНУЕШЬ, ЛУСИЯ?", "JEALOUS, LUCIA?"}, {"НЕ ТВОЕ ДЕЛО.", "NONE OF YOUR BUSINESS."}},
            {{"НАДЕЮСЬ, БЕЗ ФИНАЛА?", "LEFT OUT THE ENDING?"}, {"ЧУТЬ-ЧУТЬ. ИДИ СЮДА.", "A LITTLE. COME HERE."}, {"МОГ БЫ ПРОСТО СКАЗАТЬ.", "YOU COULD JUST TELL ME."}}},
        {{"ДОЖДЬ. МОИ КЕДЫ ПРОМОКЛИ НАСКВОЗЬ.", "IT'S POURING. MY SHOES ARE SOAKED."},
            {{"УЖЕ ЕДУ С ПОЛОТЕНЦЕМ.", "ON MY WAY WITH TOWELS."}, {"ПОТАНЦУЕМ ПОД ДОЖДЕМ?", "DANCE IN THE RAIN?"}, {"САМО ВЫСОХНЕТ.", "THEY'LL DRY."}},
            {{"И ЧАЙ ЗАХВАТИ, ЛАДНО?", "BRING TEA TOO, OKAY?"}, {"ТЫ ВЕДЕШЬ. Я БОСИКОМ.", "YOU LEAD. I'M BAREFOOT."}, {"СПАСИБО ЗА ЗАБОТУ.", "HOW THOUGHTFUL."}}},
        {{"СДЕЛАЛА НАШЕ ФОТО ОБОЯМИ. А У ТЕБЯ?", "WE'RE ON MY LOCK SCREEN. AND YOURS?"},
            {{"ТЫ У ОКЕАНА.", "YOU AT THE BEACH."}, {"ТО САМОЕ С УТРА.", "THE MORNING ONE."}, {"ЧАСЫ И ПОГОДА.", "CLOCK AND WEATHER."}},
            {{"ТО, ГДЕ Я СМЕЮСЬ?", "THE ONE OF ME LAUGHING?"}, {"НЕ ВЗДУМАЙ ПОКАЗЫВАТЬ!", "DON'T YOU DARE SHOW IT!"}, {"КАКОЙ ТЫ РОМАНТИК.", "SUCH A ROMANTIC."}}},
        {{"НЕ СПИТСЯ. ЧТО ТЫ СЕЙЧАС СЛЫШИШЬ?", "CAN'T SLEEP. WHAT DO YOU HEAR?"},
            {{"ВОЛНЫ ЗА ОКНОМ.", "WAVES OUTSIDE."}, {"СЕРДЦЕ. УГАДАЙ ЧЬЕ.", "A HEARTBEAT. WHOSE?"}, {"ТВОЙ ДЕСЯТЫЙ ЗВОНОК.", "YOUR TENTH CALL."}},
            {{"ОСТАВЬ СВЯЗЬ. ПОСЛУШАЕМ ВМЕСТЕ.", "STAY ON. LET'S LISTEN TOGETHER."}, {"ПОДВИНЬСЯ. САМА ПРОВЕРЮ.", "MOVE OVER. I'LL CHECK."}, {"ПОНЯЛА. СПОКОЙНОЙ НОЧИ.", "GOT IT. GOOD NIGHT."}}}
    }, {
        {{"ОСТАВИЛ МЕСТО РЯДОМ. ЕДЕМ?", "SAVED YOU A SEAT. COMING?"},
            {{"УЖЕ У ДВЕРИ.", "AT YOUR DOOR."}, {"Я ЗА РУЛЕМ.", "I'M DRIVING."}, {"ЕЗЖАЙ ОДИН.", "GO WITHOUT ME."}},
            {{"РЕМЕНЬ. И ПОЕХАЛИ.", "BUCKLE UP. LET'S GO."}, {"СТРАШНО. НО ДЕРЖИ КЛЮЧИ.", "SCARY. HERE ARE THE KEYS."}, {"ЛАДНО. БУДУ НА СВЯЗИ.", "OKAY. I'LL BE AROUND."}}},
        {{"КОФЕ ГОТОВ. ЧТО ЕЩЕ ХОЧЕШЬ?", "COFFEE'S READY. ANYTHING ELSE?"},
            {{"ПЯТЬ МИНУТ С ТОБОЙ.", "FIVE MINUTES WITH YOU."}, {"ПОЦЕЛУЙ ВМЕСТО САХАРА.", "A KISS FOR SUGAR."}, {"ВЫСПАТЬСЯ БЕЗ ТЕБЯ.", "SLEEP. ALONE."}},
            {{"ДАВАЙ ВСЕ УТРО.", "TAKE THE WHOLE MORNING."}, {"ОСТОРОЖНО, ГОРЯЧО.", "CAREFUL, IT'S HOT."}, {"ОСТАВЛЮ ЧАШКУ НА СТОЛЕ.", "CUP'S ON THE TABLE."}}},
        {{"МНЕ СКАЗАЛИ, ЧТО Я СКУЧНЫЙ.", "SOMEONE CALLED ME BORING TODAY."},
            {{"МНЕ С ТОБОЙ ХОРОШО.", "I LIKE BEING WITH YOU."}, {"И ПОСЛЕ ЗАКАТА ТОЖЕ?", "EVEN AFTER DARK?"}, {"НЕ СОВРАЛИ.", "THEY WERE RIGHT."}},
            {{"НУ И ЛАДНО ТОГДА.", "THEN I'M GOOD."}, {"ПРОВЕРИШЬ СЕГОДНЯ?", "WANT TO CHECK TONIGHT?"}, {"УМЕЕШЬ ПОДДЕРЖАТЬ.", "THANKS FOR THE PEP TALK."}}},
        {{"НАШЕЛ ТВОЮ ЗАКОЛКУ В МАШИНЕ.", "FOUND YOUR CLIP IN THE CAR."},
            {{"СОХРАНИ ДЛЯ МЕНЯ.", "KEEP IT SAFE."}, {"МЕТКА. ТЫ ТЕПЕРЬ МОЙ.", "MY MARK. YOU'RE MINE."}, {"ВЫБРОСИ.", "TOSS IT."}},
            {{"В БАРДАЧКЕ. КАК ВСЕГДА.", "GLOVE BOX. AS USUAL."}, {"Я ДУМАЛ, МЫ ЭТО УЖЕ РЕШИЛИ.", "THOUGHT WE SETTLED THAT."}, {"А Я ДУМАЛ, ЛЮБИМАЯ.", "THOUGHT IT WAS YOUR FAVORITE."}}},
        {{"УЖИН ПОЧТИ ГОТОВ. ТОЛЬКО НЕ СМЕЙСЯ.", "DINNER'S ALMOST READY. DON'T LAUGH."},
            {{"ПОМОЧЬ НАКРЫТЬ?", "SET THE TABLE?"}, {"ТЫ В ОДНОМ ФАРТУКЕ?", "JUST AN APRON ON?"}, {"ОПЯТЬ ДОСТАВКА?", "TAKEOUT AGAIN?"}},
            {{"БЕРИ ДВЕ ТАРЕЛКИ.", "GRAB TWO PLATES."}, {"ПРИХОДИ И УЗНАЕШЬ.", "COME FIND OUT."}, {"Я САМ ОТКРЫЛ КОРОБКУ.", "I OPENED IT MYSELF."}}},
        {{"ВЕТЕР УНЕС МОЮ КЕПКУ С ПИРСА.", "WIND TOOK MY CAP OFF THE PIER."},
            {{"КУПИМ НОВУЮ ВМЕСТЕ.", "WE'LL GET A NEW ONE."}, {"БЕЗ НЕЕ ТЫ КРАСИВЕЕ.", "BETTER WITHOUT IT."}, {"ЛОВИ БЫСТРЕЕ.", "SWIM FASTER."}},
            {{"ВЫБЕРЕШЬ САМА?", "WILL YOU PICK IT?"}, {"ТОГДА ПУСТЬ ПЛЫВЕТ.", "LET IT FLOAT THEN."}, {"ПУСТЬ РЫБЫ НОСЯТ.", "FISH CAN WEAR IT."}}},
        {{"ПОМНИШЬ ТОТ МОТЕЛЬ С РОЗОВОЙ ВЫВЕСКОЙ?", "REMEMBER THAT MOTEL WITH THE PINK SIGN?"},
            {{"И РАССВЕТ НА БАЛКОНЕ.", "AND THAT SUNRISE."}, {"И ТОНКИЕ СТЕНЫ.", "AND THE THIN WALLS."}, {"СТАРАЮСЬ ЗАБЫТЬ.", "TRYING TO FORGET."}},
            {{"И ТВОЙ СМЕХ В ШЕСТЬ УТРА.", "AND YOUR LAUGH AT SIX."}, {"В ЭТОТ РАЗ ВОЗЬМЕМ ДОМ.", "LET'S RENT A HOUSE NEXT TIME."}, {"ЛАДНО. СМЕНИМ ТЕМУ.", "OKAY. NEW SUBJECT."}}},
        {{"СЕГОДНЯ Я ВЫБИРАЮ МУЗЫКУ. ВОЗРАЖЕНИЯ?", "MY TURN TO PICK THE MUSIC. ANY VETOES?"},
            {{"ВКЛЮЧИ НАШУ.", "PLAY OUR SONG."}, {"ТОЛЬКО ЕСЛИ СПОЕШЬ.", "ONLY IF YOU SING."}, {"ПУСТЬ БУДЕТ ТИШИНА.", "LET'S HAVE SILENCE."}},
            {{"УЖЕ НАШЕЛ.", "FOUND IT ALREADY."}, {"ОКНА ЛУЧШЕ ЗАКРЫТЬ.", "BETTER SHUT THE WINDOWS."}, {"ВЫКЛЮЧАЮ.", "TURNING IT OFF."}}},
        {{"Я У ВОДЫ. СОЛНЦЕ САДИТСЯ. УСПЕЕШЬ?", "SUNSET BY THE WATER. CAN YOU MAKE IT?"},
            {{"ДАЙ МНЕ ПЯТЬ МИНУТ.", "GIVE ME FIVE."}, {"ЗАДЕРЖИ ЕГО ДЛЯ МЕНЯ.", "HOLD IT FOR ME."}, {"СМОТРИ БЕЗ МЕНЯ.", "WATCH IT ALONE."}},
            {{"Я СТОРОЖУ ГОРИЗОНТ.", "I'LL GUARD THE HORIZON."}, {"УГОВОРИЛ. НА ТРИ МИНУТЫ.", "GOT YOU THREE MINUTES."}, {"ПРИШЛЮ ФОТО.", "I'LL SEND A PICTURE."}}},
        {{"ТУТ КТО-ТО ОСТАВИЛ ПОМАДУ НА ВОРОТНИКЕ.", "FOUND LIPSTICK ON MY COLLAR."},
            {{"Я. НЕ СТИРАЙ.", "ME. KEEP IT."}, {"ПРОВЕРИМ ОТТЕНОК?", "CHECK THE SHADE?"}, {"САМ ОТСТИРАЕШЬ.", "WASH IT YOURSELF."}},
            {{"НАДЕНУ ЗАВТРА ОПЯТЬ.", "WEARING IT TOMORROW."}, {"ВТОРАЯ СТОРОНА ЧИСТАЯ.", "OTHER SIDE IS CLEAN."}, {"СПРАВЛЮСЬ.", "I'LL MANAGE."}}},
        {{"СНОВА ТВОЯ ПОЛОВИНА КРОВАТИ БОЛЬШЕ.", "YOUR SIDE OF THE BED GOT BIGGER AGAIN."},
            {{"ПОДВИНУСЬ ПОБЛИЖЕ.", "I'LL MOVE CLOSER."}, {"ТЕБЕ МЕСТО НА МНЕ.", "YOU CAN LEAN ON ME."}, {"ДИВАН СВОБОДЕН.", "COUCH IS FREE."}},
            {{"ВОТ ЭТО ЧЕСТНО.", "THAT'S FAIR."}, {"ЛУЧШИЙ ВАРИАНТ ЗА ДЕНЬ.", "BEST OFFER ALL DAY."}, {"СУРОВО, ЛУСИЯ.", "COLD, LUCIA."}}},
        {{"НЕ МОГУ УСНУТЬ. РАССКАЖЕШЬ СЕКРЕТ?", "WIDE AWAKE. TELL ME A SECRET?"},
            {{"БОЮСЬ ТЕБЯ ПОТЕРЯТЬ.", "I'M SCARED TO LOSE YOU."}, {"ТОЛЬКО НА УХО.", "ONLY IN YOUR EAR."}, {"СЕКРЕТОВ НЕТ.", "NO SECRETS."}},
            {{"Я ЗДЕСЬ. СЛЫШИШЬ?", "I'M HERE. HEAR ME?"}, {"Я УЖЕ НАКЛОНИЛСЯ.", "ALREADY LEANING IN."}, {"ЛАДНО. ОТДЫХАЙ.", "OKAY. GET SOME REST."}}}
    }
};
// Three exchanges for each non-chat action, in action order.
static const Turn turns[2][21] = {
    {
        {{"УЛЫБНИСЬ. Я СКУЧАЮ.", "SMILE. I MISS YOU."}, {"ВОТ ТАК? ИЛИ ЕЩЕ БЛИЖЕ?", "LIKE THIS? OR CLOSER?"}},
        {{"МОЙ ПЛАН НА ВЕЧЕР - ТЫ.", "MY PLAN TONIGHT? YOU."}, {"СМЕЛЫЙ ПЛАН. ОДОБРЯЮ.", "BOLD PLAN. APPROVED."}},
        {{"КРАСНЫЙ ТЕБЕ К ЛИЦУ.", "RED LOOKS GOOD ON YOU."}, {"А ТЫ МНЕ БОЛЬШЕ.", "YOU LOOK BETTER ON ME."}},
        {{"ЛОВИ ПОЦЕЛУЙ!", "CATCH THIS KISS!"}, {"ПОЙМАЛА. ТЕПЕРЬ МОЙ.", "CAUGHT IT. MINE NOW."}},
        {{"ЕЩЕ ОДИН, НА УДАЧУ.", "ONE MORE FOR LUCK."}, {"ВЕРНУ С ПРОЦЕНТАМИ.", "I'LL PAY YOU INTEREST."}},
        {{"ЭТОТ В ЩЕКУ.", "THIS ONE'S ON THE CHEEK."}, {"ТЫ ЧУТЬ ПРОМАХНУЛСЯ.", "YOU MISSED A LITTLE."}},
        {{"ТУТ ЖАРКО. ТЫ РЯДОМ?", "HOT IN HERE. YOU CLOSE?"}, {"Я ЕЩЕ ДАЖЕ НЕ ВОШЛА.", "I HAVEN'T WALKED IN YET."}},
        {{"У ТЕБЯ ЕСТЬ ЛИЦЕНЗИЯ НА ТАКОЙ ВЗГЛЯД?", "GOT A PERMIT FOR THAT LOOK?"}, {"АРЕСТУЕШЬ, КРАСАВЧИК?", "GONNA ARREST ME, HANDSOME?"}},
        {{"СГОРЕЛ. ОТ ТВОИХ ФОТО.", "YOUR PICS SET ME ON FIRE."}, {"МНЕ ВЫЗЫВАТЬ ПОЖАРНЫХ?", "SHOULD I CALL FOR HELP?"}},
        {{"ПРАВДА.", "TRUTH."}, {"Я ПЕРВАЯ НАПИСАЛА. НЕРВНИЧАЛА УЖАСНО.", "I TEXTED FIRST. I WAS SO NERVOUS."}},
        {{"ДЕЙСТВИЕ.", "DARE."}, {"ПОТАНЦУЙ СО МНОЙ БЕЗ МУЗЫКИ.", "DANCE WITH ME. NO MUSIC."}},
        {{"ПАС НА ЭТОТ РАЗ.", "I'LL PASS THIS TIME."}, {"ТОГДА ХОД ЗА МНОЙ.", "MY TURN THEN."}},
        {{"ИСПОЛНЕНО, КАК ПРОСИЛА.", "DONE, JUST AS YOU ASKED."}, {"ТЫ ЗАПОМНИЛ. ОБОЖАЮ.", "YOU REMEMBERED. LOVE IT."}},
        {{"ВСЕ РАДИ ТВОЕЙ УЛЫБКИ.", "ANYTHING FOR THAT SMILE."}, {"ЛАДНО, Я РАСТАЯЛА.", "OKAY, I MELTED."}},
        {{"ЗАГАДЫВАЙ ЕЩЕ.", "MAKE ANOTHER WISH."}, {"НЕТ, ТЕПЕРЬ ТВОЯ ОЧЕРЕДЬ.", "NO, YOUR TURN NOW."}},
        {{"ОБНИМАЮ. Я РЯДОМ.", "BIG HUG. I'M HERE."}, {"НЕ ОТПУСКАЙ ПОКА.", "DON'T LET GO YET."}},
        {{"ТЕБЕ НЕ НАДО БЫТЬ СИЛЬНОЙ ВСЕГДА.", "YOU CAN LET YOUR GUARD DOWN."}, {"ВОТ ЭТОГО МНЕ НЕ ХВАТАЛО.", "I NEEDED TO HEAR THAT."}},
        {{"ХОЧЕШЬ, ПРОСТО ПОМОЛЧИМ?", "WANT SOME QUIET COMPANY?"}, {"ДА. СЯДЬ ПОБЛИЖЕ.", "YES. SIT CLOSER."}},
        {{"СПОКОЙНОЙ НОЧИ, ЛУСИЯ.", "GOOD NIGHT, LUCIA."}, {"ПРИСНИСЬ МНЕ, ЛАДНО?", "MEET ME IN MY DREAMS?"}},
        {{"СПИ. Я ЗАКРОЮ ОКНА.", "SLEEP. I'LL SHUT THE WINDOWS."}, {"И СВЕТ. ЦЕЛУЮ.", "AND THE LIGHTS. KISSES."}},
        {{"ОСТАВИЛ ТЕБЕ ПОДУШКУ.", "SAVED YOU A PILLOW."}, {"МНЕ БОЛЬШЕ НРАВИТСЯ ТВОЕ ПЛЕЧО.", "I PREFER YOUR SHOULDER."}}
    }, {
        {{"СНИМИ ОЧКИ. ХОЧУ ВИДЕТЬ ГЛАЗА.", "TAKE THE SHADES OFF. LET ME SEE YOU."}, {"ТОЛЬКО НЕ СМОТРИ ТАК.", "JUST DON'T LOOK AT ME LIKE THAT."}},
        {{"ТЫ В КУРСЕ, ЧТО ТЫ МОЙ ТИП?", "YOU KNOW YOU'RE MY TYPE?"}, {"НАКОНЕЦ-ТО УГАДАЛ.", "FINALLY GOT IT RIGHT."}},
        {{"УЛЫБНИСЬ МНЕ ЕЩЕ РАЗ.", "SMILE FOR ME AGAIN."}, {"УЖЕ. ДОВОЛЬНА?", "DONE. HAPPY?"}},
        {{"ЛОВИ ПОЦЕЛУЙ!", "CATCH THIS KISS!"}, {"ОДИН? ЛОВИ ДВА.", "JUST ONE? HERE'S TWO."}},
        {{"ЦЕЛУЮ В ЛОБ.", "A KISS ON THE FOREHEAD."}, {"ЭТО ЗА ХОРОШЕЕ ПОВЕДЕНИЕ?", "IS THAT FOR BEHAVING?"}},
        {{"СОХРАНИ ДО ВЕЧЕРА.", "SAVE THIS TILL TONIGHT."}, {"ЛУЧШЕ ВРУЧИ ЛИЧНО.", "I'D LIKE IT IN PERSON."}},
        {{"КАКИЕ У ТЕБЯ ПЛАНЫ НА МОИ ГУБЫ?", "ANY PLANS FOR MY LIPS?"}, {"ПЕРЕНЕСУ ВСЕ ВСТРЕЧИ.", "I'LL CLEAR MY CALENDAR."}},
        {{"ЗДЕСЬ ЖАРКО ИЛИ ЭТО ТЫ?", "IS IT HOT OR IS IT YOU?"}, {"Я ПРОВЕРЯЛ. ТУТ ПРОХЛАДНО.", "I CHECKED. THE AC WORKS."}},
        {{"НА ВСЕХ ПАССАЖИРОВ ТАК СМОТРИШЬ?", "DO YOU STARE AT ALL YOUR PASSENGERS?"}, {"ТОЛЬКО НА ТЕХ, КТО КРАДЕТ КЕПКИ.", "ONLY THE CAP THIEVES."}},
        {{"ПРАВДА.", "TRUTH."}, {"ДА, Я РЕВНОВАЛ. ЧУТЬ-ЧУТЬ.", "YEAH, I WAS JEALOUS. A LITTLE."}},
        {{"ДЕЙСТВИЕ.", "DARE."}, {"ПОЦЕЛУЙ МЕНЯ НА СВЕТОФОРЕ.", "KISS ME AT THE LIGHT."}},
        {{"ПАС НА ЭТОТ РАЗ.", "I'LL PASS THIS TIME."}, {"ЛАДНО. ДОЛГ ЗАПИШУ.", "OKAY. YOU OWE ME."}},
        {{"ЖЕЛАНИЕ ИСПОЛНЕНО.", "WISH GRANTED."}, {"ТЫ ДЕРЖИШЬ СЛОВО.", "YOU KEEP YOUR WORD."}},
        {{"РАДИ ТЕБЯ - ЛЕГКО.", "FOR YOU? EASY."}, {"Я ЗНАЛ, ЧТО ТЫ СМОЖЕШЬ.", "KNEW YOU COULD DO IT."}},
        {{"ТАК ЛУЧШЕ?", "BETTER NOW?"}, {"НАМНОГО. ИДИ КО МНЕ.", "MUCH BETTER. COME HERE."}},
        {{"ДАЙ МНЕ РУКУ.", "GIVE ME YOUR HAND."}, {"ВОТ. ДЕРЖИ КРЕПЧЕ.", "HERE. HOLD TIGHT."}},
        {{"МОЖЕШЬ ВЫДОХНУТЬ.", "YOU CAN BREATHE NOW."}, {"С ТОБОЙ ПОЛУЧАЕТСЯ.", "WITH YOU I CAN."}},
        {{"Я НА ТВОЕЙ СТОРОНЕ.", "I'M ON YOUR SIDE."}, {"ЭТО ГЛАВНОЕ.", "THAT'S WHAT MATTERS."}},
        {{"СПИ, ДЖЕЙСОН.", "SLEEP WELL, JASON."}, {"ДО УТРА, РОДНАЯ.", "SEE YOU TOMORROW, LOVE."}},
        {{"ЗАКРЫВАЙ ГЛАЗА.", "CLOSE YOUR EYES."}, {"ЕСЛИ ТЫ ТОЖЕ.", "ONLY IF YOU DO TOO."}},
        {{"ДОБРЫХ СНОВ, МИЛЫЙ.", "SWEET DREAMS, BABE."}, {"РАЗБУЖУ ТЕБЯ КОФЕ.", "I'LL WAKE YOU WITH COFFEE."}}
    }
};

static const Line wishes[4] = {
    {"ПОФЛИРТУЙ СО МНОЙ", "FLIRT WITH ME"},
    {"ПРИШЛИ ПОЦЕЛУЙ", "SEND ME A KISS"},
    {"РАССМЕШИ МЕНЯ", "MAKE ME LAUGH"},
    {"СЫГРАЕМ В ПРАВДУ?", "TRUTH OR DARE?"},
};
static const Line setbacks[2][6] = {
    {{"ЯСНО. НЕ МЕШАЮ.", "GOT IT. I'LL GO."}, {"ПРОСТО ОБНИМИ МЕНЯ.", "JUST HOLD ME."},
     {"УЖЕ БЫЛО. УДИВИ!", "TRY SOMETHING NEW!"}, {"ДАЙ МНЕ СЕКУНДУ.", "GIVE ME A SECOND."},
     {"ДОЖДИСЬ ВЕЧЕРА.", "WAIT TILL TONIGHT."}, {"ЛУСИЯ СПИТ.", "LUCIA IS ASLEEP."}},
    {{"Я ПОНЯЛ. ДО ПОТОМ.", "OKAY. SEE YOU."}, {"Я ВЫМОТАН. ПОЗЖЕ?", "I'M BEAT. LATER?"},
     {"ГДЕ-ТО Я ЭТО СЛЫШАЛ.", "HEARD THAT BEFORE."}, {"МИНУТКУ, ЛУСИЯ.", "ONE SEC, LUCIA."},
     {"ЕЩЕ РАНО ДЛЯ СНА.", "TOO EARLY FOR BED."}, {"ДЖЕЙСОН СПИТ.", "JASON IS ASLEEP."}}
};
