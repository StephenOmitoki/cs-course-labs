from abc import ABC, abstractmethod


class Button(ABC):

    @abstractmethod
    def on_click(self):
        pass


class ControlButton(Button):
    def on_click(self):
        print("Control button clicked")


class RegularButton(Button):
    def on_click(self):
        print("Regular button clicked")


buttons = [ControlButton(), RegularButton(), ControlButton()]

for button in buttons:
    button.on_click()
