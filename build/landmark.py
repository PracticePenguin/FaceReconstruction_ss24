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


#########
a = [x for x in """128.916
102.519
 210.77
304.458
307.531
108.474
195.748
146.389
218.984
160.966
241.854
151.053
155.915
 79.364
192.928
81.8899
250.476
85.2727
 284.7
89.667
173.227
207.879
256.171
213.519
""".split()]

lst = []
for i in range(int(len(a)/2)):
    lst.append((int(float(a[2*i])), int(float(a[2*i+1]))))



########





image = cv2.imread(args.image)
#image = imutils.resize(image, width=500)
gray = cv2.cvtColor(image, cv2.COLOR_BGR2GRAY).astype("uint8")
# detect faces in the grayscale image
rects = detector(gray, 1)
r = rects.pop(0)
landmarks = predictor(gray, r)
if args.print:
	cv2.rectangle(image, (r.left(), r.top()), (r.right(), r.bottom()), (0, 255, 0), 2)
	for i in [0,8, 16,31,33,35,36, 39, 42,45,48,54]: #range(landmarks.num_parts):
		cv2.circle(image, (landmarks.part(i).x, landmarks.part(i).y), 2, (0, 0, 255), -1)
	for i in range(len(lst)):
		print(lst[i])
		cv2.circle(image, lst[i], 2, (0, 255, 255), -1)

	cv2.imshow("Output", image)
	cv2.waitKey(0)
with open("landmarks.log", "w") as f:
	lm = ""
	for i in [0,8, 16,31,33,35,36, 39, 42,45,48,54]:
		lm += str(landmarks.part(i).x) + " " + str(landmarks.part(i).y) + "\n"
	f.write(lm)
