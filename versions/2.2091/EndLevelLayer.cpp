#include "EndLevelLayer.h"

#include "GameManager.h"

using namespace cocos2d;

const char* EndLevelLayer::getEndText()
{
    if (!GM->getGameVariable(kGVRandomOption001)) {
    int idx = rand() % 18;

    switch (idx) {
            case 2: return "Good Job!"; break;
            case 3: return "Well Done!"; break;
            case 4: return "Impressive!"; break;
            case 5: return "Amazing!"; break;
            case 6: return "Incredible!"; break;
            case 7: return "Skillful!"; break;
            case 8: return "Brilliant!"; break;
            case 9: return "You are... The One!"; break;
            case 10: return "How is this possible!?"; break;
            case 11: return "You beat me..."; break;
            case 12: return "Challenge Breaker!"; break;
            case 13: return "I am speechless..."; break;
            case 14: return "Reflex Master!"; break;
            case 15: return "Not bad!"; break;
            case 16: return "Warp Speed!"; break;
            case 17: return "Y u do dis?"; break;
            default: return "Awesome!"; break;
    }
    }
    else
    {
        int idx = rand() % 100;

        switch (idx) {
            case 1: return "Took you long enough..."; break;
            case 2: return "Teach me oh great one";
            case 3: return "Haxxor?"; break;
            case 4: return "Tripple spikes?"; break;
            case 5: return "RubRubRubRubRubRub"; break;
            case 6: return "SO FAST"; break;
            case 7: return "Hmmmmmmmmmmm"; break;
            case 8: return "Ship part was cool"; break;
            case 9: return "Timing could be better"; break;
            case 10: return "I cant hear the music."; break;
            case 11: return "Pump. It. Up."; break;
            case 12: return "I am Batman"; break;
            case 13: return "Take a break."; break;
            case 14: return "AFK"; break;
            case 15: return "he protec"; break;
            case 16: return "Kappa"; break;
            case 17: return "lol is lol backwards"; break;
            case 18: return "Dr. Click"; break;
            case 19: return "Speedrun complete"; break;
            case 20: return "YEEEEEEEEEEEEEEEEEEES!"; break;
            case 21: return "Why are we here, just to suffer?"; break;
            case 22: return "HOW!?"; break;
            case 23: return "Task failed successfully"; break;
            case 24: return "ok boomling"; break;
            case 25: return "I am not not impressed"; break;
            case 26: return "You are inevitable"; break;
            case 27: return "Sorry I fell asleep. Do it again?"; break;
            case 28: return "Did we win?"; break;
            case 29: return "Big brain moment"; break;
            case 30: return "E"; break;
            case 31: return "Nice song"; break;
            case 32: return "QUACK"; break;
            case 33: return "OMG Poggers"; break;
            case 34: return "pogchamp"; break;
            case 35: return "That's Sus"; break;
            case 36: return "BASED"; break;
            case 37: return "Fluked"; break;
            case 38: return "RubRub Approves"; break;
            case 39: return "NOICE"; break;
            case 40: return "You were not the Impostor"; break;
            case 41: return "I have the highground"; break;
            case 42: return "You got the W"; break;
            case 43: return "After a mental breakdown"; break;
            case 44: return "Not 1 attempt but ok"; break;
            case 45: return "Cool, now beat it with your eyes closed"; break;
            case 46: return "Some doubted... it happened"; break;
            case 47: return "Press alt + f4 for secret way"; break;
            case 48: return "Are ya winning son?"; break;
            case 49: return "el pepe"; break;
            case 50: return "LET'S ROCK IT!"; break;
            case 51: return "Well done... Now try to complete it without any checkpoints!"; break;
            case 52: return "You're cheating aren't you?"; break;
            case 53: return "YOU CANNOT VERIFY A LEVEL IF IT HAS A START POSITION!"; break;
            case 54: return "That doesnt count"; break;
            case 55: return "why am i argentina"; break;
            case 56: return "You are fuk map"; break;
            case 57: return "Robert Game"; break;
            case 58: return "You can now play as Luigi!"; break;
            case 59: return "these nuts"; break;
            case 60: return "What the BEEP was that?"; break;
            case 61: return "do it again I wasn't looking"; break;
            case 62: return "youre going to brazil"; break;
            case 63: return "Never Gonna Give You Up"; break;
            case 64: return "You cannot level a verify if the start pos has a checkpoint."; break;
            case 65: return "You popped off fr."; break;
            case 66: return "EMERGENCY MEETING!!!"; break;
            case 67: return "L"; break;
            case 68: return "huhu yo"; break;
            case 69: return "u have winned"; break;
            case 70: return "We're making balls ladies and gentleman"; break;
            case 71: return "I like ya cut G"; break;
            case 72: return "HOW"; break;
            case 73: return "Not impressive I beat that in like 2 seconds"; break;
            case 74: return "Does anyone read this?"; break;
            case 75: return "Uh oh, forgot to record"; break;
            case 76: return "Boy that's cap"; break;
            case 77: return "Time to go outside"; break;
            case 78: return "F in the chat"; break;
            case 79: return "Don't forget to thank the bus driver"; break;
            case 80: return "I can't believe you've done this"; break;
            case 81: return "Take a break!"; break;
            case 82: return "Update 2.3 coming soon"; break;
            case 83: return "She's in love with the concept..."; break;
            case 84: return "RobTop said funny messages, not cringe"; break;
            case 85: return "You're a pro? Name every Demon then"; break;
            case 86: return "poggie woggie"; break;
            case 87: return "Well yes, but actually no."; break;
            case 88: return "Robala Topala approves"; break;
            case 89: return "Ropert Topert disapproves"; break;
            case 90: return "Never before have I seen such skill"; break;
            case 91: return "Listen here you little..."; break;
            case 92: return "kinda sloppy but ok u win"; break;
            case 93: return "This is why you have no friends"; break;
            case 94: return "BEHOLD, an endscreen comment!"; break;
            case 95: return "To be continued..."; break;
            case 96: return "Have you just... DASHED it???"; break;
            case 97: return "Why am I spending time on these messages"; break;
            case 98: return "Harder than FNF"; break;
            case 99: return "BUT BRO, DO YOU EVEN LIFT!?"; break;
            default: return "DROP THE BEAT"; break;
        }
    }
}