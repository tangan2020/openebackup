#
# This file is a part of the open-eBackup project.
# This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
# If a copy of the MPL was not distributed with this file, You can obtain one at
# http://mozilla.org/MPL/2.0/.
#
# Copyright (c) [2024] Huawei Technologies Co.,Ltd.
#
# THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
# EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
# MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
#

from common.common import execute_cmd
from common.const import CMDResult
from common.logger import Logger
from common.util import check_user_utils
from common.util.cmd_utils import cmd_format
from common.util.exec_utils import check_path_valid
from postgresql.common.error_code import ErrorCode
from postgresql.common.pg_exec_sql import ExecPgSql
from postgresql.common.const import PgConst
import re

LOGGER = Logger().get_logger("postgresql.log")

def get_version(pid, client_path, os_username, enable_root=0):
    LOGGER.info(f"Get pgsql version!pid: {pid}")
    if not check_user_utils.check_os_user(os_username):
        LOGGER.error(f"Get pgsql version fail, os user {os_username} is invalid.")
        return False, ErrorCode.GET_VERSION_FAILED
    if not enable_root:
        if not check_user_utils.check_path_owner(client_path, [os_username]):
            LOGGER.error("Client path and os user is not matching.")
            return False, ErrorCode.GET_VERSION_FAILED
    if not check_path_valid(client_path, False, False):
        LOGGER.error(f"pg_ctl path[{client_path}] is invalid")
        return False, ErrorCode.GET_VERSION_FAILED
    cmd = cmd_format("su - {} -c '{} --version'", os_username, client_path)
    return_code, std_out, err = execute_cmd(cmd)
    if return_code != CMDResult.SUCCESS.value:
        LOGGER.error(f"Get pgsql version error!pid: {pid}, error: {err}")
        return False, ErrorCode.GET_VERSION_FAILED
    version = std_out.split(" ")[-1].strip()
    
    # 检查是否为highgo数据库
    cmd2 = cmd_format("su - {} -c '{} --highgo-version'", os_username, client_path)
    return_code2, std_out2, err2 = execute_cmd(cmd2)
    
    if return_code2 == CMDResult.SUCCESS.value:
        # 如果highgo版本命令成功，解析版本信息并添加到原版本号
        match = re.search(r'(\w+)-\w+-(\d+\.\d+\.\d+)', std_out2)
        if match:
            db_type = match.group(1)  # 如 'hgdb'
            hg_version = match.group(2)  # 如 '9.0.1'
            version = f"{version}-{db_type}_{hg_version}"
    
    LOGGER.info(f"Success get pgsql version version:{version}!pid: {pid}")
    return True, version
def get_version2(pid, client_path, os_username, enable_root=0, db_user='postgres', db_pwd='postgres', db_port=5432, client_path_info=None):
    """
    获取polar-pg的版本
    
    :param pid: 进程ID
    :param client_path: 客户端路径
    :param os_username: 操作系统用户名
    :param enable_root: 是否启用root权限
    :param db_user: 数据库用户
    :param db_pwd: 数据库密码
    :param db_port: 数据库端口
    :client_path_info: 客户端安装路径信息不组合
    :return: 成功标志与版本号或错误码
    """
    version_suffix  = ""
    LOGGER.info(f"Get pgsql version two!pid: {pid}")
    if not check_user_utils.check_os_user(os_username):
        LOGGER.error(f"Get pgsql version fail, os user {os_username} is invalid.")
        return False, ErrorCode.GET_VERSION_FAILED
    if not enable_root:
        if not check_user_utils.check_path_owner(client_path, [os_username]):
            LOGGER.error("Client path and os user is not matching.")
            return False, ErrorCode.GET_VERSION_FAILED
    if not check_path_valid(client_path, False, False):
        LOGGER.error(f"pg_ctl path[{client_path}] is invalid")
        return False, ErrorCode.GET_VERSION_FAILED

    # 初始化 ExecPgSql 实例并传入必要参数
    LOGGER.info(f"Get pgsql version LINE:75 ! pid: {pid}")
    try:
        exec_pg_instance = ExecPgSql(pid=pid, client_path=client_path_info, service_ip='127.0.0.1', port=db_port)
        LOGGER.info(f"Get pgsql version LINE:78 ! pid: {pid}")
    except Exception as e:
        LOGGER.error(f"Failed to initialize ExecPgSql instance: {e}")
        return False, ErrorCode.GET_VERSION_FAILED
    LOGGER.info(f"Get pgsql version LINE:81 ! pid: {pid}")
    sql_cmd = "SELECT version();"
    # 对 exec_sql_cmd 调用添加异常处理
    try:
        result = exec_pg_instance.exec_sql_cmd_resource(os_user_name=os_username, sql_cmd=sql_cmd, db_user_name=db_user, db_pwd=db_pwd)
    except Exception as e:
        LOGGER.error(f"Execute SQL command failed: {e}")
        return False, ErrorCode.GET_VERSION_FAILED

    LOGGER.info(f"Get pgsql version LINE:85 ! pid: {pid}")
    
    if not result[0]:
        LOGGER.error(f"Get pgsql version error!pid: {pid}, error: {result[2]}")
        return False, ErrorCode.GET_VERSION_FAILED
    
    LOGGER.info(f"Get pgsql version LINE:91 ! pid: {pid}")
    std_out = result[1]

    # 增加类型和空值校验
    if not isinstance(std_out, str):
        LOGGER.error("执行SQL返回结果无效，无法解析版本信息。")
        return False, ErrorCode.GET_VERSION_FAILED
    
    # 优先匹配 PolarDB 版本
    polar_match = re.search(r'(PolarDB \d+\.\d+\.\d+\.\d+)', std_out)
    if polar_match:
        polar_version_full = polar_match.group(1)
        formatted_version = polar_version_full.replace(' ', '-').replace('PolarDB-', PgConst.POLAR_PG_TAG + '_')
        LOGGER.info(f"Success get polar-pg version version:{formatted_version}!pid: {pid}")
        version_suffix = f"{formatted_version}"

    # 如果不是 PolarDB，则检查是否为 PostgreSQL 版本
    # 检查是否为特殊的highgo数据库
    cmd2 = cmd_format("su - {} -c '{} --highgo-version'", os_username, client_path)
    
    return_code2, std_out2, err2 = execute_cmd(cmd2)
    if return_code2 == CMDResult.SUCCESS.value:
        match = re.search(r'(\w+)-\w+-(\d+\.\d+\.\d+)', std_out2)
        if match:
            db_type = match.group(1)  # 如 'hgdb'
            hg_version = match.group(2)  # 如 '9.0.1'
            version_suffix = f"{db_type}_{hg_version}"
    # 检查是否为PostgreSQL 数据库        
    pg_match = re.search(r'PostgreSQL (\d+\.\d+)(?:\.\d+)*', std_out)
    if pg_match:
        version = pg_match.group(1)
        LOGGER.info(f"Success get pgsql version version:{version}!pid: {pid}")
        if version_suffix:
            version = f"{version}-{version_suffix}" # 添加特殊版本后缀
        else:
            version = f"{version}"
        return True, version

    # 都不匹配则返回错误
    LOGGER.error("未找到 PolarDB 或 PostgreSQL 版本信息")
    return False, ErrorCode.GET_VERSION_FAILED2


