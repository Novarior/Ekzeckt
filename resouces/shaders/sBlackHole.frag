// Signed distance drawing methods 
#ifdef GL_ES
precision mediump float;
#endif

in vec4 vert_pos;

uniform vec2 iResolution;
uniform vec2 iObjectPos;
uniform float iObjectRadius;
uniform vec2 iViewCenter;
uniform vec2 iViewSize;
uniform float iTime;

#define SCALE 2

vec4 mainImage(vec4 fragColor,vec4 fragCoord){
    // Convert from screen coordinates to world coordinates
    vec2 screenUv = fragCoord.xy / iResolution.xy;
    // Account for view transformation using view center and view size
    vec2 worldPos = vec2(iViewCenter.x, -iViewCenter.y) + (screenUv - 0.5) * iViewSize;
    // Vector from object center to current pixel
    vec2 toPixel = SCALE * (worldPos - vec2(iObjectPos.x + iObjectRadius,-iObjectPos.y - iObjectRadius));
    float distToCenter = length(toPixel);
    vec2 normalizedPos = toPixel / iObjectRadius;

    vec2 offset = vec2(cos(iTime/2.0), sin(iTime));
    vec3 light_color = vec3(0.9, 0.65, 0.5);
    float light = 0.1 / distance(normalize(normalizedPos), normalizedPos);

    if(length(normalizedPos) < 1.0)
        light *= 0.1 / distance(normalize(normalizedPos-offset), normalizedPos-offset);

    fragColor = vec4(light*light_color, 1.0);

    if(length(normalizedPos) > 1.){
        float luminance = dot(fragColor.rgb, vec3(0.299, 0.587, 0.114));
        fragColor.a = luminance;
    }
 
    return fragColor;
}

void main(){
    // this used coz SFML propetryes use it
    gl_FragColor=mainImage(gl_FragColor,gl_FragCoord);
}