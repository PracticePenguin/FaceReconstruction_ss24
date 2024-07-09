#from imutils import face_utils
import numpy as np
import argparse
#import imutils
import dlib
import cv2

parser = argparse.ArgumentParser()
parser.add_argument("-i", "--image", required=True,
	help="path to input image")
parser.add_argument("-p", "--print", required=False,
	default=False, help="prints the image with rectangles and landmarks")
args = parser.parse_args()

detector = dlib.get_frontal_face_detector()
predictor = dlib.shape_predictor("shape_predictor_68_face_landmarks.dat")

image = cv2.imread(args.image)
#image = imutils.resize(image, width=500)
gray = cv2.cvtColor(image, cv2.COLOR_BGR2GRAY).astype("uint8")
# detect faces in the grayscale image
rects = detector(gray, 1)
r = rects.pop(0)
landmarks = predictor(gray, r)
if args.print:
    cv2.rectangle(image, (r.left(), r.top()), (r.right(), r.bottom()), (0, 255, 0), 2)
    for i in range(landmarks.num_parts):
            cv2.circle(image, (landmarks.part(i).x, landmarks.part(i).y), 2, (0, 0, 255), -1)
    cv2.imshow("Output", image)
    cv2.waitKey(0)
with open("landmarks.log", "w") as f:
	lm = ""
	for i in range(landmarks.num_parts):
		lm += str(landmarks.part(i).x) + " " + str(landmarks.part(i).y) + "\n"
	f.write(lm)
