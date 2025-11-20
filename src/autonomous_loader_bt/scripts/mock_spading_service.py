#!/usr/bin/env python3
# -*- coding: utf-8 -*-

"""
mock_spading_service.py
=======================

一个可交互的ROS服务节点，用于模拟 /spadingPose 服务。
它可以通过键盘按键在两种模式之间切换，以测试不同的行为树分支。

模式:
1.  **Zero Mode**: 服务返回 (0.0, 0.0)，用于测试行为树的“导航到中心点 -> 再次请求”逻辑。
2.  **Real Point Mode**: 服务返回一个固定的非零坐标，用于测试直接导航流程。

按键:
-   `t`: 在两种模式之间切换 (Toggle)。
-   `q`: 退出脚本。
"""

import rospy
import sys
import select
import termios
import tty
import threading
from geometry_msgs.msg import Pose
from autonomous_loader_msgs.srv import spadingPose, spadingPoseResponse

class MockSpadingService:
    def __init__(self):
        self.lock = threading.Lock()
        self.return_zero_mode = True  # 初始模式为返回 (0,0)
        self.real_point = (10.0, 10.0) # 非零模式下返回的坐标

        rospy.init_node('mock_spading_service')
        self.service = rospy.Service('/spadingPose', spadingPose, self.handle_request)
        
        self.print_status()
        rospy.loginfo("[MockSpadingService] /spadingPose service is ready.")

    def handle_request(self, req):
        """服务请求的回调函数。"""
        with self.lock:
            rospy.loginfo(f"[MockSpadingService] Received request for pileID: {req.pileID}")
            
            response = spadingPoseResponse()
            response.pose_output = Pose()
            response.pose_output.position.z = 0.0
            response.pose_output.orientation.w = 1.0

            if self.return_zero_mode:
                response.pose_output.position.x = 0.0
                response.pose_output.position.y = 0.0
                rospy.loginfo("[MockSpadingService] Responding in Zero Mode: (0.0, 0.0)")
            else:
                response.pose_output.position.x = self.real_point[0]
                response.pose_output.position.y = self.real_point[1]
                rospy.loginfo(f"[MockSpadingService] Responding in Real Point Mode: {self.real_point}")
            
            return response

    def toggle_mode(self):
        """切换返回模式。"""
        with self.lock:
            self.return_zero_mode = not self.return_zero_mode
        self.print_status()

    def print_status(self):
        """打印当前状态。"""
        mode = "Zero Mode (returns 0,0)" if self.return_zero_mode else f"Real Point Mode (returns {self.real_point})"
        rospy.loginfo(f"\n\033[93mCurrent Mode: {mode}. Press 't' to toggle, 'q' to quit.\033[0m")

def main():
    service_provider = MockSpadingService()
    
    old_settings = termios.tcgetattr(sys.stdin)
    tty.setraw(sys.stdin.fileno())

    try:
        while not rospy.is_shutdown():
            if select.select([sys.stdin], [], [], 0.5)[0]:
                key = sys.stdin.read(1)
                if key == 't':
                    service_provider.toggle_mode()
                elif key == 'q':
                    rospy.loginfo("Exiting...")
                    break
    finally:
        termios.tcsetattr(sys.stdin, termios.TCSADRAIN, old_settings)

if __name__ == "__main__":
    main()
