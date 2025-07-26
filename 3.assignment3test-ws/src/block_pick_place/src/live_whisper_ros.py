#!/usr/bin/env python3

import os
import whisper
import rospy
from block_pick_place.msg import ColumnCommand
import string
import pyttsx3
import time


# Initialize pyttsx3 engine once
engine = pyttsx3.init()
engine.setProperty('rate', 150)   # Optional: set speaking speed
engine.setProperty('volume', 1.0) # Optional: set volume

def parse_column(text):
    words = text.lower().split()
    word_to_number = {
        "one": 1, "two": 2, "three": 3, "four": 4,
        "five": 5, "six": 6, "seven": 7
    }
    for i, word in enumerate(words):
        if word in ["column", "slot", "position"]:
            if i + 1 < len(words):
                # Strip punctuation for robustness
                next_word = words[i + 1].strip(string.punctuation)
                if next_word.isdigit():
                    return int(next_word)
                elif next_word in word_to_number:
                    return word_to_number[next_word]
    return None

def robot_speak(text):
    engine.say(text)
    engine.runAndWait()

def main():
    rospy.init_node('live_whisper_ros')
    pub = rospy.Publisher('/column_command', ColumnCommand, queue_size=10)
    model = whisper.load_model("base")
    rospy.loginfo("Listening for commands...")

    try:
        while not rospy.is_shutdown():
            os.system("arecord -f cd -t wav -d 3 -r 16000 temp_command.wav > /dev/null 2>&1")
            result = model.transcribe("temp_command.wav", fp16=False)
            text = result["text"]
            rospy.loginfo(f"Recognized: {text}")
            col = parse_column(text)
            if col and 1 <= col <= 7:
                pub.publish(ColumnCommand(column=col))
                rospy.loginfo(f"Published column {col}")
                robot_speak(f"Inserting in column {col}.")
                time.sleep(4) # Wait for the robot to process the command
            else:
                if text.strip() != "":  # Only speak error if something was recognized
                    robot_speak("Sorry, I did not understand. Please say a column number between one and seven.")
                    time.sleep(2) # Give some time before the next command
            os.remove("temp_command.wav")
    except KeyboardInterrupt:
        print("\nShutting down gracefully.")

if __name__ == '__main__':
    main()
