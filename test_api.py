"""Проверка работающего сервера. Python 3, без сторонних библиотек."""
import json
import math
import os
import urllib.request
import urllib.error

BASE = os.environ.get("REST_URL", "http://127.0.0.1:8080")
def request(path, body=None, token=None, raw=None):
    data = raw.encode() if raw is not None else (json.dumps(body).encode() if body is not None else None)
    headers = {"Content-Type": "application/json"}
    if token: headers["Authorization"] = "Bearer " + token
    req = urllib.request.Request(BASE + path, data=data, headers=headers)
    try:
        with urllib.request.urlopen(req, timeout=10) as r:
            return r.status, json.loads(r.read())
    except urllib.error.HTTPError as e:
        try: return e.code, json.loads(e.read())
        except (ValueError, UnicodeError): return e.code, {}

status, login = request("/api/v1.1/auth/login", {"username":os.environ.get("REST_USER","user1"),"password":os.environ.get("REST_PASSWORD","user1")})
if status != 200 or "token" not in login:
    raise SystemExit("Не удалось войти. Проверьте пользователя и пароль.")
token = login["token"]
path = "/api/v1.1/works/calc-individual"
cases = [
    ({"shape":"square","a":5},200,20),
    ({"shape":"rectangle","a":6,"b":4},200,20),
    ({"shape":"triangle","a":3,"b":4,"c":5},200,12),
    ({"shape":"circle","radius":2},200,4*math.pi),
    ({"shape":"circle","diameter":4},200,4*math.pi),
    ({"shape":"square","a":1.5},200,6),
    ({"shape":"square","a":0},400,None),
    ({"shape":"square","a":-1},400,None),
    ({"shape":"rectangle","a":3},400,None),
    ({"shape":"triangle","a":1,"b":2,"c":3},400,None),
    ({"shape":"circle","radius":2,"diameter":4},400,None),
    ({"shape":"circle"},400,None),
    ({"shape":"hexagon","a":2},400,None),
    ({"shape":"square","a":"5"},400,None),
    ({"shape":"square","a":5,"b":2},400,None),
    ({},400,None),
    ('{"shape":"square","a":1,"a":2}',400,None),
    ('{"shape":"square","a":1e999}',400,None),
    ('{',400,None),
]
failures = 0
for i,(body,expected,value) in enumerate(cases,1):
    status,result = request(path, token=token, raw=body) if isinstance(body,str) else request(path,body,token)
    ok = status == expected and (value is None or math.isclose(result.get("perimeter",float("nan")),value,rel_tol=1e-5,abs_tol=1e-5))
    print(f"{i:02} {'OK' if ok else 'FAIL'} HTTP {status}")
    failures += not ok
status,_ = request(path,{"shape":"square","a":5})
ok = status == 401
print(f"20 {'OK' if ok else 'FAIL'} HTTP {status} без токена")
failures += not ok
status,history = request("/api/v1.1/works/history-individual?limit=10",token=token)
ok = status == 200 and isinstance(history,list) and len(history)>0
print(f"История {'OK' if ok else 'FAIL'} HTTP {status}")
failures += not ok
print(f"Ошибок: {failures}")
raise SystemExit(bool(failures))
