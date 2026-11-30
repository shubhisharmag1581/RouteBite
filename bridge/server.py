from http.server import HTTPServer, BaseHTTPRequestHandler
import json
import os
import subprocess
from urllib.parse import urlparse, parse_qs


ROOT = os.path.abspath(
    os.path.join(
        os.path.dirname(__file__),
        ".."
    )
)

GUI_FOLDER = os.path.join(
    ROOT,
    "gui"
)

API_EXE = os.path.join(
    ROOT,
    "routebite_api.exe"
)


class RouteBiteHandler(BaseHTTPRequestHandler):

    def send_json(self, data, status=200):

        body = json.dumps(data).encode("utf-8")

        self.send_response(status)

        self.send_header(
            "Content-Type",
            "application/json"
        )

        self.send_header(
            "Access-Control-Allow-Origin",
            "*"
        )

        self.send_header(
            "Content-Length",
            str(len(body))
        )

        self.end_headers()

        self.wfile.write(body)


    def run_backend(self, arguments):

        try:

            result = subprocess.run(
                [API_EXE] + arguments,
                capture_output=True,
                text=True,
                timeout=10
            )

            output = result.stdout.strip()

            if not output:

                return {
                    "success": False,
                    "error":
                        "C backend returned no data"
                }

            return json.loads(output)


        except FileNotFoundError:

            return {
                "success": False,
                "error":
                    "routebite_api.exe not found"
            }


        except json.JSONDecodeError:

            return {
                "success": False,
                "error":
                    "Invalid JSON from C backend"
            }


        except subprocess.TimeoutExpired:

            return {
                "success": False,
                "error":
                    "C backend timed out"
            }


        except Exception as error:

            return {
                "success": False,
                "error": str(error)
            }


    def do_GET(self):

        parsed = urlparse(self.path)

        path = parsed.path


        # =====================================
        # BACKEND STATUS
        # =====================================

        if path == "/api/status":

            data = self.run_backend(
                ["status"]
            )

            self.send_json(data)

            return


        # =====================================
        # ROUTE
        # =====================================

        if path == "/api/route":

            params = parse_qs(
                parsed.query
            )

            try:

                source = int(
                    params.get(
                        "source",
                        ["-1"]
                    )[0]
                )

                destination = int(
                    params.get(
                        "destination",
                        ["-1"]
                    )[0]
                )

            except ValueError:

                self.send_json(
                    {
                        "success": False,
                        "error":
                            "Invalid node values"
                    },
                    400
                )

                return


            data = self.run_backend(
                [
                    "route",
                    str(source),
                    str(destination)
                ]
            )

            self.send_json(data)

            return


        # =====================================
        # STATIC GUI FILES
        # =====================================

        if path == "/":

            file_path = os.path.join(
                GUI_FOLDER,
                "index.html"
            )

        else:

            requested = path.lstrip("/")

            file_path = os.path.join(
                GUI_FOLDER,
                requested
            )


        if not os.path.isfile(file_path):

            self.send_error(
                404,
                "File not found"
            )

            return


        extension = os.path.splitext(
            file_path
        )[1]


        content_types = {

            ".html": "text/html",

            ".css": "text/css",

            ".js": "application/javascript",

            ".png": "image/png",

            ".jpg": "image/jpeg",

            ".jpeg": "image/jpeg",

            ".svg": "image/svg+xml"

        }


        content_type = content_types.get(
            extension,
            "application/octet-stream"
        )


        with open(
            file_path,
            "rb"
        ) as file:

            content = file.read()


        self.send_response(200)

        self.send_header(
            "Content-Type",
            content_type
        )

        self.send_header(
            "Content-Length",
            str(len(content))
        )

        self.end_headers()

        self.wfile.write(content)


    def do_POST(self):

        parsed = urlparse(
            self.path
        )


        # =====================================
        # SMART DISPATCH
        # =====================================

        if parsed.path != "/api/dispatch":

            self.send_json(
                {
                    "success": False,
                    "error":
                        "Unknown API endpoint"
                },
                404
            )

            return


        try:

            length = int(
                self.headers.get(
                    "Content-Length",
                    "0"
                )
            )


            body = self.rfile.read(
                length
            )


            request = json.loads(
                body.decode(
                    "utf-8"
                )
            )


        except Exception:

            self.send_json(
                {
                    "success": False,
                    "error":
                        "Invalid JSON request"
                },
                400
            )

            return


        try:

            order_id = int(
                request["orderId"]
            )


            restaurant_node = int(
                request["restaurantNode"]
            )


            destination = int(
                request["destination"]
            )


            riders = request[
                "riders"
            ]


        except (
            KeyError,
            ValueError,
            TypeError
        ):

            self.send_json(
                {
                    "success": False,
                    "error":
                        "Missing dispatch data"
                },
                400
            )

            return


        if not riders:

            self.send_json(
                {
                    "success": False,
                    "error":
                        "No riders supplied"
                },
                400
            )

            return


        arguments = [
            "dispatch",
            str(order_id),
            str(restaurant_node),
            str(destination),
            str(len(riders))
        ]


        for rider in riders:

            try:

                rider_id = int(
                    rider["id"]
                )

                name = str(
                    rider["name"]
                )

                node = int(
                    rider["node"]
                )

                capacity = int(
                    rider["capacity"]
                )

                current_orders = int(
                    rider["currentOrders"]
                )

                available = (
                    1
                    if rider["available"]
                    else 0
                )


            except (
                KeyError,
                ValueError,
                TypeError
            ):

                self.send_json(
                    {
                        "success": False,
                        "error":
                            "Invalid rider data"
                    },
                    400
                )

                return


            arguments.extend(
                [
                    str(rider_id),
                    name,
                    str(node),
                    str(capacity),
                    str(current_orders),
                    str(available)
                ]
            )


        data = self.run_backend(
            arguments
        )

        self.send_json(data)


def main():

    host = "127.0.0.1"

    port = 8080


    print()

    print("=" * 55)

    print(
        "ROUTEBITE GUI BRIDGE"
    )

    print("=" * 55)

    print(
        f"GUI: http://{host}:{port}"
    )

    print(
        "Backend: routebite_api.exe"
    )

    print(
        "API: C17 Route + Smart Dispatch"
    )

    print()

    print(
        "Press Ctrl+C to stop."
    )

    print("=" * 55)

    print()


    server = HTTPServer(
        (host, port),
        RouteBiteHandler
    )


    try:

        server.serve_forever()


    except KeyboardInterrupt:

        print(
            "\nRouteBite bridge stopped."
        )

        server.server_close()


if __name__ == "__main__":

    main()