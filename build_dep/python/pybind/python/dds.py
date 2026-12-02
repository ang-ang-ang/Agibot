#!/usr/bin/env python3

# -*- coding: utf-8 -*-
"""Module for init environment."""

import ctypes
import importlib
import os
import sys
import threading
import time
import agibot_gdk

from enum import unique, Enum
# from google.protobuf.descriptor_pb2 import FileDescriptorProto

class GDKQoSHistory(Enum):
    KEEP_LAST = 0
    KEEP_ALL = 1

class GDKQoSReliability(Enum):
    RELIABLE = 0
    BEST_EFFORT = 1

class GDKQoSDurability(Enum):
    TRANSIENT_LOCAL = 0
    VOLATILE = 1

class GDKQoS(object):
    def __init__(self, history=GDKQoSHistory.KEEP_LAST, depth=10, reliability=GDKQoSReliability.RELIABLE, durability=GDKQoSDurability.TRANSIENT_LOCAL):
        self.history = history
        self.depth = depth
        self.reliability = reliability
        self.durability = durability
    
    def __str__(self) -> str:
        return f"QoS(history={self.history}, depth={self.depth}, reliability={self.reliability}, durability={self.durability})"
    
    def to_internal_qos(self):
        internal_qos = agibot_gdk.QoS()
        internal_qos.history = agibot_gdk.QoSHistory.kKeepLast if self.history == GDKQoSHistory.KEEP_LAST else agibot_gdk.QoSHistory.kKeepAll
        internal_qos.depth = self.depth
        internal_qos.reliability = agibot_gdk.QoSReliability.kReliable if self.reliability == GDKQoSReliability.RELIABLE else agibot_gdk.QoSReliability.kBestEffort
        internal_qos.durability = agibot_gdk.QoSDurability.kTransientLocal if self.durability == GDKQoSDurability.TRANSIENT_LOCAL else agibot_gdk.QoSDurability.kVolatile
        return internal_qos

class Publisher(object):
    def __init__(self, name, gdk_internal_publisher):
        self.name = name
        self.gdk_internal_publisher = gdk_internal_publisher
        self.frame_id = 0

    # data is a protobuf message
    def publish(self, data, pub_info = None):
        if pub_info is None:
            pub_info = agibot_gdk.PubMsgInfo()
            pub_info.source_ts_ns = time.time_ns()
            pub_info.user_process_time = 0
            pub_info.frame_id = self.frame_id
            self.frame_id += 1
        # 直接传递 protobuf message 对象
        return self.gdk_internal_publisher.publish(data, pub_info)


class Subscriber(object):
    def __init__(self, name, subscriber, data_type):
        self.name = name
        self.gdk_internal_subscriber = subscriber
        self.data_type = data_type

    def read_frame_with_statistics(self, timestamp_ns):
        # 返回的是序列化的 bytes，需要反序列化为 protobuf message 对象
        proto_bytes = self.gdk_internal_subscriber.read_frame_nearest(timestamp_ns)
        if proto_bytes is not None and len(proto_bytes) > 0:
            proto = self.data_type()
            proto.ParseFromString(bytes(proto_bytes))
            return proto
        return None

    def read_frame_nearest(self, timestamp_ns):
        proto = self.read_frame_with_statistics(timestamp_ns)
        return proto

class Client(object):
    def __init__(self, name, client, response_type):
        self.name = name
        self.gdk_internal_client = client
        self.response_type = response_type

    def wait_for_service(self, timeout_ms=-1):
        return self.gdk_internal_client.wait_for_service(timeout_ms)

    def call(self, request, timeout_ms=-1):
        # request: protobuf message
        if not hasattr(request, 'SerializeToString'):
            raise TypeError('request must be protobuf message')
        # 传递 protobuf message 对象，返回的是序列化的 bytes，需要反序列化
        resp_bytes = self.gdk_internal_client.call(request, timeout_ms)
        if resp_bytes is not None and len(resp_bytes) > 0:
            resp = self.response_type()
            resp.ParseFromString(bytes(resp_bytes))
            return resp
        return None

class Service(object):
    def __init__(self, name, service):
        self.name = name
        self.gdk_internal_service = service
class Node(object):
    def __init__(self, name):
        self.list_publisher = []
        self.list_subscriber = []
        self.list_client = []
        self.list_service = []
        self.subs = {}
        self.pubs = {}
        self.services = {}
        self.mutex = threading.Lock()
        self.callbacks = {}

    def __del__(self):
        for publisher in self.list_publisher:
            del publisher
        for subscriber in self.list_subscriber:
            del subscriber
        for client in self.list_client:
            del client
        for service in self.list_service:
            del service
 
    # def register_message(self, file_desc):
    #     for dep in file_desc.dependencies:
    #         self.register_message(dep)
    #     proto = FileDescriptorProto()
    #     file_desc.CopyToProto(proto)
    #     proto.name = file_desc.name
    #     desc_str = proto.SerializeToString()
    #     agibot_gdk.RegisterPythonMessage(desc_str)

    def create_publisher(self, name, data_type, qos: GDKQoS):
        """
        create a channel publisher for send message to another channel.
        """
        # self.register_message(data_type.DESCRIPTOR.file)
        datatype = data_type.DESCRIPTOR.full_name
        internal_qos = qos.to_internal_qos()
        # 传递 message_type (descriptor.full_name)
        internal_publisher = agibot_gdk.Publisher(name, datatype, internal_qos)
        publisher = Publisher(name, internal_publisher)
        self.list_publisher.append(publisher)
        return publisher

    def subscriber_callback(self, name):
        internal_subscriber, callback, data_type, wait_new = self.subs[name]
        # 返回的是序列化的 bytes，需要反序列化为 protobuf message 对象
        proto_bytes, msg_info = internal_subscriber.subscribe(wait_new)
        # print(f"[python] subscriber_callback: {name} {msg_info.source_ts_ns} {msg_info.user_process_time}")
        if proto_bytes is not None and len(proto_bytes) > 0:
            if data_type is not None:
                proto = data_type()
                proto.ParseFromString(bytes(proto_bytes))
            else:
                proto = proto_bytes
            if callback is not None:
                callback(proto, msg_info)
            else:
                raise Exception(f"[python] subscriber_callback: callback is None")
        else:
            raise Exception(f"[python] subscriber_callback: proto_bytes is empty")
        return 0

    def create_subscriber(self, name, data_type, qos: GDKQoS, callback):
        self.mutex.acquire()
        if name in self.subs.keys():
            self.mutex.release()
            return None
        self.mutex.release()

        # self.register_message(data_type.DESCRIPTOR.file)

        datatype = data_type.DESCRIPTOR.full_name
        internal_qos = qos.to_internal_qos()
        # 传递 message_type (descriptor.full_name)
        internal_subscriber = agibot_gdk.Subscriber(name, datatype, internal_qos)
        if internal_subscriber is None:
            return None

        wait_new = False
        sub = (internal_subscriber, callback, data_type, wait_new)
        self.mutex.acquire()
        self.subs[name] = sub
        self.mutex.release()
        internal_subscriber.register_python_callback(lambda x: self.subscriber_callback(x))

        subscriber = Subscriber(name, internal_subscriber, data_type)
        self.list_subscriber.append(subscriber)
        return subscriber

    def create_client(self, service_name, request_type, response_type, qos: GDKQoS):
        # register messages for request/response to ensure descriptors loaded
        # self.register_message(request_type.DESCRIPTOR.file)
        # self.register_message(response_type.DESCRIPTOR.file)
        request_type_name = request_type.DESCRIPTOR.full_name
        response_type_name = response_type.DESCRIPTOR.full_name
        internal_qos = qos.to_internal_qos()
        # 传递 request_type 和 response_type (descriptor.full_name)
        internal_client = agibot_gdk.Client(service_name, request_type_name, response_type_name, internal_qos)
        client = Client(service_name, internal_client, response_type)
        self.list_client.append(client)
        return client
    
    def service_callback(self, service_name):
        internal_service, callback, request_type, response_type = self.services[service_name]
        # 返回的是序列化的 bytes，需要反序列化为 protobuf message 对象
        req_bytes = internal_service.read()
        if callback is not None:
            if req_bytes is None or len(req_bytes) == 0:
                raise Exception(f"[python] service_callback: req_bytes is empty")
            request = request_type()
            request.ParseFromString(bytes(req_bytes))
            response = callback(request)
            if not hasattr(response, 'SerializeToString'):
                raise TypeError('service callback must return protobuf response')
            # 传递 protobuf message 对象
            internal_service.write(response)
        else:
            raise Exception(f"[python] service_callback: callback is None")
        return 0

    def create_service(self, service_name, request_type, response_type, qos: GDKQoS, callback):
        self.mutex.acquire()
        if service_name in self.services.keys():
            self.mutex.release()
            return None
        self.mutex.release()

        # self.register_message(request_type.DESCRIPTOR.file)
        # self.register_message(response_type.DESCRIPTOR.file)

        request_type_name = request_type.DESCRIPTOR.full_name
        response_type_name = response_type.DESCRIPTOR.full_name
        internal_qos = qos.to_internal_qos()
        # 传递 request_type 和 response_type (descriptor.full_name)
        internal_service = agibot_gdk.Service(service_name, request_type_name, response_type_name, internal_qos)
        if internal_service is None:
            return None

        service = (internal_service, callback, request_type, response_type)
        self.mutex.acquire()
        self.services[service_name] = service
        print(f"[python] create_service: {service_name}")
        self.mutex.release()
        internal_service.register_python_callback(lambda x: self.service_callback(x))

        service = Service(service_name, internal_service)
        self.list_service.append(service)
        return service

def release_dds(self):
    agibot_gdk.release_dds()